#pragma once
#include <stdbool.h>
#include <stdint.h>
void jdsp_boot(const char *exefs);
void jdsp_stock_meter(const short *s, unsigned frames, unsigned channels);
bool jdsp_active(void);
int jdsp_channels(void);
void jdsp_report(void);
bool jdsp_stock_low(void);
bool jdsp_shadow(uint64_t end, volatile bool *quit);
uint32_t rt_jdsp_low(void);
