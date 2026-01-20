#ifndef JTAG_TRACE_H
#define JTAG_TRACE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    JTAG_TRACE_OP_SET_TCK = 0,
    JTAG_TRACE_OP_SET_TMS = 1,
    JTAG_TRACE_OP_SET_TDI = 2,
    JTAG_TRACE_OP_READ_TDO = 3
} JTAG_TraceOp;

typedef struct {
    uint32_t tick;
    uint8_t op;
    uint8_t value;
} JTAG_TraceEvent;

void JTAG_Trace_Init(JTAG_TraceEvent *buffer, uint32_t capacity);
void JTAG_Trace_Reset(void);
void JTAG_Trace_Enable(uint8_t enable);
void JTAG_Trace_Advance(uint32_t ticks);
void JTAG_Trace_Record(JTAG_TraceOp op, uint8_t value);
void JTAG_Trace_DelayLoop(uint32_t loops);

uint32_t JTAG_Trace_GetCount(void);
uint32_t JTAG_Trace_GetCapacity(void);
uint32_t JTAG_Trace_GetDropped(void);
const JTAG_TraceEvent *JTAG_Trace_GetBuffer(void);

#ifdef JTAG_TRACE_WRAP_IO
void JTAG_Set_TCK(uint32_t value);
void JTAG_Set_TMS(uint32_t value);
void JTAG_Set_TDI(uint32_t value);
uint32_t JTAG_Get_TDO(void);

static inline void JTAG_Trace_Set_TCK(uint32_t value)
{
    JTAG_Set_TCK(value);
    JTAG_Trace_Record(JTAG_TRACE_OP_SET_TCK, (uint8_t)(value & 1U));
}

static inline void JTAG_Trace_Set_TMS(uint32_t value)
{
    JTAG_Set_TMS(value);
    JTAG_Trace_Record(JTAG_TRACE_OP_SET_TMS, (uint8_t)(value & 1U));
}

static inline void JTAG_Trace_Set_TDI(uint32_t value)
{
    JTAG_Set_TDI(value);
    JTAG_Trace_Record(JTAG_TRACE_OP_SET_TDI, (uint8_t)(value & 1U));
}

static inline uint32_t JTAG_Trace_Get_TDO(void)
{
    uint32_t value = JTAG_Get_TDO();
    JTAG_Trace_Record(JTAG_TRACE_OP_READ_TDO, (uint8_t)(value & 1U));
    return value;
}
#endif

#ifdef __cplusplus
}
#endif

#endif
