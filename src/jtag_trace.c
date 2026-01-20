#include "jtag_trace.h"

typedef struct {
    JTAG_TraceEvent *buffer;
    uint32_t capacity;
    uint32_t count;
    uint32_t dropped;
    uint32_t tick;
    uint8_t enabled;
} JTAG_TraceState;

static JTAG_TraceState g_trace;

void JTAG_Trace_Init(JTAG_TraceEvent *buffer, uint32_t capacity)
{
    g_trace.buffer = buffer;
    g_trace.capacity = capacity;
    g_trace.count = 0U;
    g_trace.dropped = 0U;
    g_trace.tick = 0U;
    g_trace.enabled = 1U;
}

void JTAG_Trace_Reset(void)
{
    g_trace.count = 0U;
    g_trace.dropped = 0U;
    g_trace.tick = 0U;
}

void JTAG_Trace_Enable(uint8_t enable)
{
    g_trace.enabled = (enable != 0U) ? 1U : 0U;
}

void JTAG_Trace_Advance(uint32_t ticks)
{
    g_trace.tick += ticks;
}

void JTAG_Trace_Record(JTAG_TraceOp op, uint8_t value)
{
    if (g_trace.enabled == 0U || g_trace.buffer == NULL || g_trace.capacity == 0U) {
        return;
    }

    if (g_trace.count >= g_trace.capacity) {
        g_trace.dropped++;
        return;
    }

    g_trace.buffer[g_trace.count].tick = g_trace.tick;
    g_trace.buffer[g_trace.count].op = (uint8_t)op;
    g_trace.buffer[g_trace.count].value = (uint8_t)(value & 1U);
    g_trace.count++;
}

void JTAG_Trace_DelayLoop(uint32_t loops)
{
    volatile uint32_t delay;

    for (delay = 0U; delay < loops; delay++) {
    }

    JTAG_Trace_Advance(loops);
}

uint32_t JTAG_Trace_GetCount(void)
{
    return g_trace.count;
}

uint32_t JTAG_Trace_GetCapacity(void)
{
    return g_trace.capacity;
}

uint32_t JTAG_Trace_GetDropped(void)
{
    return g_trace.dropped;
}

const JTAG_TraceEvent *JTAG_Trace_GetBuffer(void)
{
    return g_trace.buffer;
}
