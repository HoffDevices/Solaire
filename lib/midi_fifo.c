/*
* midi_fifo.c
*/


// init
static inline void midi_fifo_init(MIDI_FIFO *q) {
    q->head = q->tail = q->snap = 0;
}


// empty
static inline bool midi_fifo_is_empty(const MIDI_FIFO *q) {
    return q->head == q->tail;
}


// full
static inline bool midi_fifo_is_full(const MIDI_FIFO *q) {
    return ((q->head + 1) % MIDI_FIFO_SIZE) == q->tail;  // single empty slot scheme
}


// push (producer)
static inline bool midi_fifo_push(MIDI_FIFO *q, const MIDI_MSG *msg) {
    uint16_t head = q->head;
    uint16_t next = (uint16_t)((head + 1) % MIDI_FIFO_SIZE);  //wrap around (ring buffer)
    if (next == q->tail) return false;  // full
    q->buffer[head] = *msg;  // 1) write payload
    __asm volatile ("" ::: "memory");  // 2) publish barrier (compiler fence)
    q->head = next;  // 3) advance head (publish)
    return true;
}


// Peek at the next message only if it's before the snapshot boundary
static inline bool midi_fifo_peek_until_snapshot(const MIDI_FIFO *q, MIDI_MSG *out) {
    if (q->tail == q->snap) return false;   // nothing left from this snapshot
    *out = q->buffer[q->tail];
    return true;
}


// Take a snapshot of producer progress (read once at start of pass)
static inline void midi_fifo_take_snapshot(MIDI_FIFO *q) {
    q->snap = q->head;   // single-word read; fine for SPSC
}


// Optionally discard everything up to the snapshot in one shot
static inline void midi_fifo_clear_until_snapshot(MIDI_FIFO *q) {
    q->tail = q->snap;
}


// Keep only the *latest* occurrence for each prefix key of length `prefix_len` in [tail .. snap). Earlier duplicates are removed; non-matching (LEN < prefix_len) are kept.
// Returns the number of messages removed. Updates q->snap to the new boundary.
static inline uint16_t midi_fifo_prune_latest_by_prefix(MIDI_FIFO *q, uint8_t prefix_len) {
    if (prefix_len == 0 || prefix_len > 3) return 0;           // nothing to do / invalid
    if (q->tail == q->snap) return 0;                          // empty window

    const uint16_t end = q->snap;
    uint16_t read  = q->tail;
    uint16_t write = q->tail;
    uint16_t removed = 0;

    // For each message, keep it only if there's NO later message with the same prefix.
    while (read != end) {
        const MIDI_MSG *m = &q->buffer[read];
        bool keep = true;

        if (m->LEN >= prefix_len) {
            // look ahead for a later duplicate of the same prefix
            uint16_t look = (uint16_t)((read + 1) % MIDI_FIFO_SIZE);
            while (look != end) {
                const MIDI_MSG *n = &q->buffer[look];
                if (n->LEN >= prefix_len &&
                    memcmp(m->MSG, n->MSG, prefix_len) == 0) {
                    keep = false;  // there is a newer version; drop this one
                    break;
                }
                look = (uint16_t)((look + 1) % MIDI_FIFO_SIZE);
            }
        }
        // else (LEN < prefix_len): keep as-is

        if (keep) {
            if (write != read) q->buffer[write] = *m;
            write = (uint16_t)((write + 1) % MIDI_FIFO_SIZE);
        } else {
            removed++;
        }

        read = (uint16_t)((read + 1) % MIDI_FIFO_SIZE);
    }

    // New snapshot boundary after compaction
    q->snap = write;
    return removed;
}


// Test if a given pattern (prefix) exists in the pruned snapshot window. If `out` is non-NULL, returns the *matching message* found (the one present post-prune).
// Returns true if found; false otherwise. Does not modify tail/head/snap.
static inline bool midi_fifo_check_until_snapshot(const MIDI_FIFO *q, const uint8_t *pattern, uint8_t prefix_len,  MIDI_MSG *out)
{
    if (!pattern || prefix_len == 0 || prefix_len > 3) return false;
    if (q->tail == q->snap) return false;

    uint16_t idx = q->tail;
    const uint16_t end = q->snap;

    while (idx != end) {
        const MIDI_MSG *m = &q->buffer[idx];
        if (m->LEN >= prefix_len && memcmp(m->MSG, pattern, prefix_len) == 0) {
            if (out) *out = *m;
            return true;
        }
        idx = (uint16_t)((idx + 1) % MIDI_FIFO_SIZE);
    }
    return false;
}


// Dumps all messages that existed at snapshot time to the USB monitor.
// Does NOT modify q->tail (pure peek). Returns how many messages were sent.
// Precondition: q->snap has been set (e.g., via midi_fifo_take_snapshot(&q)).
static inline uint16_t midi_fifo_dump_to_usb_until_snapshot(const MIDI_FIFO *q) {
    uint16_t sent = 0;
    uint16_t idx  = q->tail;
    const uint16_t stop = q->snap;

    // nothing captured at snapshot time
    if (idx == stop) return 0;

    while (idx != stop) {
        const MIDI_MSG *m = &q->buffer[idx];

        // guard against malformed entries; your producer should only write 1..3
        if (m->LEN >= 1 && m->LEN <= 3 && MIDI_USB.send) {
            MIDI_USB.send((uint8_t *)m->MSG, (uint32_t)m->LEN);
            ++sent;
        }

        idx = (uint16_t)((idx + 1) % MIDI_FIFO_SIZE);
    }
    return sent;
}
