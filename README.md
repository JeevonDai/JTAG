TMS570 JTAG 验证

## 记录 JTAG 波形（软件追踪思路）

底层 IO 拉脚与延时是可观测的，结合轻量级追踪即可记录 JTAG 波形。这里提供了
`src/jtag_trace.{h,c}`，用于记录 TCK/TMS/TDI 的电平变化与 TDO 采样事件，并用
逻辑 tick 对齐你的延时循环。

### 使用方式（示例）

1. 预分配事件缓冲区并初始化追踪
2. 用 `JTAG_Trace_Set_*` 包装原始 GPIO 操作
3. 在每段延时循环后调用 `JTAG_Trace_Advance(loops)` 或直接改用
   `JTAG_Trace_DelayLoop(loops)`，这样可以把逻辑时间轴还原为波形

```c
#define JTAG_TRACE_WRAP_IO
#include "jtag_trace.h"

static JTAG_TraceEvent trace_buf[4096];

void JTAG_Trace_Setup(void)
{
    JTAG_Trace_Init(trace_buf, 4096);
    JTAG_Trace_Enable(1);
}

uint32_t JTAG_Shift_Bit(uint32_t tms, uint32_t tdi)
{
    uint32_t tdo;
    volatile uint32_t delay;

    JTAG_Trace_Set_TCK(0);
    JTAG_Trace_Set_TMS(tms);
    JTAG_Trace_Set_TDI(tdi);
    for (delay = 0; delay < 10; delay++) {
    }
    JTAG_Trace_Advance(10);

    JTAG_Trace_Set_TCK(1);
    for (delay = 0; delay < 10; delay++) {
    }
    JTAG_Trace_Advance(10);
    tdo = JTAG_Trace_Get_TDO();

    JTAG_Trace_Set_TCK(0);
    for (delay = 0; delay < 10; delay++) {
    }
    JTAG_Trace_Advance(10);

    return tdo;
}
```

> 说明：tick 只是逻辑时间，实际换算成 ns/us 可用硬件定时器或一次性标定。
