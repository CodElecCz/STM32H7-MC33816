/*
 * json_helper.h
 *
 *  Created on: Oct 25, 2020
 *      Author: TURCAR
 */

#ifndef INC_JSON_HELPER_H_
#define INC_JSON_HELPER_H_

#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include "tiny-json.h"

#ifdef __cplusplus
extern "C" {
#endif

int json_escape_str(char *dst, size_t dst_size, const char *src);
bool json_copy_utf8_string(const json_t *prop, char *dst, size_t dst_size);

#ifdef __cplusplus
}
#endif

#endif /* INC_JSON_HELPER_H_ */
