/*
 * hse_probe.h
 *
 *  Created on: 2026. 12. 20.
 *      Author: justjhst
 */

#ifndef HSE_PROBE_H_
#define HSE_PROBE_H_
#include <stdint.h>
uint8_t HSE_Probe_Run(uint32_t timeout_ms); /* 1:HSERDY 성공, 0:타임아웃 */


#endif /* HSE_PROBE_H_ */
