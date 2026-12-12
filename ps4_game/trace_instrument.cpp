#include "ultramodern/ps4_trace.hpp"
#include "ultramodern/scheduler_tick.hpp"
#include "trace_instrument.h"

using ultramodern::now_ms;

void psr_instrument_enter(const char* name, uint64_t ms) {
    psr_trace_now("[faint-diag] enter %s t=%llums", name,
                  (unsigned long long)ms);
}

void psr_instrument_exit(const char* name, uint64_t ms) {
    psr_trace_now("[faint-diag] exit %s t=%llums", name,
                  (unsigned long long)ms);
}

void psr_instrument_recvmesg_before(const char* name, uint64_t ms) {
    psr_trace_now("[faint-diag] recv-before %s t=%llums", name,
                  (unsigned long long)ms);
}

void psr_instrument_recvmesg_after(const char* name, uint64_t ms) {
    psr_trace_now("[faint-diag] recv-after %s t=%llums", name,
                  (unsigned long long)ms);
}

uint64_t psr_instrument_now_ms(void) {
    return now_ms();
}

void psr_instrument_trace(const char* fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    if (n <= 0) {
        return;
    }
    if ((size_t)n >= sizeof(buf) - 1) {
        n = (int)sizeof(buf) - 2;
    }
    buf[n] = '\n';
    ps4trace::emit(buf, (size_t)n + 1);
}

// ── Freeze diagnosis: render request delivery latency ──────────────────
// Tracks the time between the game thread posting a render request to
// D_8008468C and the graphics thread receiving it via osRecvMesg.
// The queue has capacity 1, so there is at most one request pending.
static volatile uint64_t s_rr_send_ms = 0;       // send timestamp
static volatile uint32_t s_rr_seq = 0;            // sequential request ID
static volatile uint32_t s_rr_pending = 0;        // 1 = sent, not yet received
// Aggregates (cumulative, never reset — the report reads the final values)
static volatile uint64_t s_rr_lat_sum = 0;
static volatile uint32_t s_rr_lat_count = 0;
static volatile uint32_t s_rr_lat_max = 0;
static volatile uint32_t s_rr_lat_over_100 = 0;
static volatile uint32_t s_rr_lat_over_500 = 0;
static volatile uint32_t s_rr_lat_over_1000 = 0;

void psr_dp_request_sent(void) {
    s_rr_send_ms = now_ms();
    s_rr_seq++;
    s_rr_pending = 1;
}

void psr_dp_request_received(void) {
    if (!s_rr_pending) return;  // no correlated send
    const uint64_t now = now_ms();
    const uint64_t send = s_rr_send_ms;
    const uint32_t lat = (now > send) ? (uint32_t)(now - send) : 0;
    s_rr_pending = 0;

    s_rr_lat_sum += lat;
    s_rr_lat_count++;
    if (lat > s_rr_lat_max) s_rr_lat_max = lat;
    if (lat > 100) s_rr_lat_over_100++;
    if (lat > 500) s_rr_lat_over_500++;
    if (lat > 1000) s_rr_lat_over_1000++;

    if (lat > 500) {
        // ALWAYS logged: a >500 ms delivery latency is a freeze candidate.
        psr_trace_now("[rr-lat] FREEZE-CANDIDATE req_id=%u lat=%ums "
                      "(over100=%u over500=%u over1000=%u)",
                      (unsigned)s_rr_seq, (unsigned)lat,
                      (unsigned)s_rr_lat_over_100,
                      (unsigned)s_rr_lat_over_500,
                      (unsigned)s_rr_lat_over_1000);
    } else if (lat > 100) {
        static uint32_t rr_slow_log_n = 0;
        const uint32_t rn = rr_slow_log_n++;
        if (rn < 8 || (rn & 15) == 0) {
            psr_trace_now("[rr-lat] lat=%ums (count=%u)",
                          (unsigned)lat, (unsigned)(rn + 1));
        }
    }
}
