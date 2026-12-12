#ifndef PS4_TRACE_INSTRUMENT_H
#define PS4_TRACE_INSTRUMENT_H

// Instrumentação somente-leitura para diagnóstico do freeze de desmaio.
// Estas funções são implementadas em C++ (trace_instrument.cpp) e expostas
// como extern "C" para que possam ser chamadas do código C recompilado
// em generated/*.c.
#ifdef __cplusplus
extern "C" {
#endif

// Log de entrada/saída de função com timestamp monotônico.
void psr_instrument_enter(const char* name, uint64_t ms);
void psr_instrument_exit(const char* name, uint64_t ms);

// Log de bloqueio em osRecvMesg (antes e depois).
void psr_instrument_recvmesg_before(const char* name, uint64_t ms);
void psr_instrument_recvmesg_after(const char* name, uint64_t ms);

// Timestamp monotônico atual (ms), para ser usado pelos chamadores C.
uint64_t psr_instrument_now_ms(void);

// Log bruto (wrapper extern "C" sobre psr_trace_now), para uso em C puro.
void psr_instrument_trace(const char* fmt, ...)
    __attribute__((format(printf, 1, 2)));

// ── Freeze diagnosis: render request delivery latency ──────────────────
// Called by the game thread before osSendMesg(D_8008468C) [render request].
// Captures the send timestamp and increments the request ID.
void psr_dp_request_sent(void);
// Called by the graphics thread after osRecvMesg(D_8008468C) returns.
// Calculates the delivery latency from the stored send timestamp.
void psr_dp_request_received(void);

#ifdef __cplusplus
}
#endif

#endif // PS4_TRACE_INSTRUMENT_H
