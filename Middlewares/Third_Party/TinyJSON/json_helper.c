#include "json_helper.h"
#include "tiny-json.h"

/**
 * Escapes a null-terminated string into a destination buffer for safe JSON output.
 * Always null-terminates dst (if dst_size > 0) and prevents buffer overflows.
 *
 * @param dst      Destination buffer for the JSON-escaped string
 * @param dst_size Total size of destination buffer in bytes
 * @param src      Null-terminated input string (UTF-8 safe)
 * @return         Number of characters written (excluding null terminator),
 *                 or -1 if the output was truncated due to small dst_size.
 */
int json_escape_str(char *dst, size_t dst_size, const char *src) {
    if (!dst || dst_size == 0) return -1;
    if (!src) {
        dst[0] = '\0';
        return 0;
    }

    size_t j = 0;
    for (size_t i = 0; src[i] != '\0'; i++) {
        unsigned char c = (unsigned char)src[i];
        const char *esc = NULL;
        char unicode_buf[7];

        switch (c) {
            case '\"': esc = "\\\""; break;
            case '\\': esc = "\\\\"; break;
            case '\b': esc = "\\b";  break;
            case '\f': esc = "\\f";  break;
            case '\n': esc = "\\n";  break;
            case '\r': esc = "\\r";  break;
            case '\t': esc = "\\t";  break;
            default:
                // Escape remaining ASCII control characters (0x00 - 0x1F)
                if (c < 0x20) {
                    snprintf(unicode_buf, sizeof(unicode_buf), "\\u%04x", c);
                    esc = unicode_buf;
                }
                break;
        }

        if (esc) {
            for (size_t k = 0; esc[k] != '\0'; k++) {
                if (j + 1 >= dst_size) { // Leave 1 byte for '\0'
                    dst[j] = '\0';
                    return -1;
                }
                dst[j++] = esc[k];
            }
        } else {
            // Regular ASCII and multi-byte UTF-8 bytes pass straight through
            if (j + 1 >= dst_size) {
                dst[j] = '\0';
                return -1;
            }
            dst[j++] = (char)c;
        }
    }

    dst[j] = '\0';
    return (int)j;
}

// Copies & unescapes a tiny-json JSON_TEXT value into dst without splitting UTF-8 chars
bool json_copy_utf8_string(const json_t *prop, char *dst, size_t dst_size) {
    if (!dst || dst_size == 0) return false;
    dst[0] = '\0';

    if (!prop || json_getType(prop) != JSON_TEXT) return false;
    const char *src = json_getValue(prop);
    if (!src) return false;

    size_t j = 0;
    for (size_t i = 0; src[i] != '\0'; ) {
        uint8_t temp[4];
        size_t seq_len = 0;

        if (src[i] == '\\' && src[i + 1] != '\0') {
            i++; // Skip '\'
            switch (src[i]) {
                case '\"': temp[0] = '\"'; seq_len = 1; i++; break;
                case '\\': temp[0] = '\\'; seq_len = 1; i++; break;
                case '/':  temp[0] = '/';  seq_len = 1; i++; break;
                case 'b':  temp[0] = '\b'; seq_len = 1; i++; break;
                case 'f':  temp[0] = '\f'; seq_len = 1; i++; break;
                case 'n':  temp[0] = '\n'; seq_len = 1; i++; break;
                case 'r':  temp[0] = '\r'; seq_len = 1; i++; break;
                case 't':  temp[0] = '\t'; seq_len = 1; i++; break;
                case 'u': {
                    // Decode \uXXXX (e.g., \u011b -> 'ě' in UTF-8)
                    char hex[5] = {0};
                    int valid = 1;
                    for (int k = 0; k < 4; k++) {
                        if (!src[i + 1 + k]) { valid = 0; break; }
                        hex[k] = src[i + 1 + k];
                    }
                    if (valid) {
                        uint16_t cp = (uint16_t)strtol(hex, NULL, 16);
                        if (cp <= 0x7F) {
                            temp[0] = (uint8_t)cp;
                            seq_len = 1;
                        } else if (cp <= 0x7FF) {
                            temp[0] = 0xC0 | (cp >> 6);
                            temp[1] = 0x80 | (cp & 0x3F);
                            seq_len = 2;
                        } else {
                            temp[0] = 0xE0 | (cp >> 12);
                            temp[1] = 0x80 | ((cp >> 6) & 0x3F);
                            temp[2] = 0x80 | (cp & 0x3F);
                            seq_len = 3;
                        }
                        i += 5; // 'u' + 4 hex digits
                    } else {
                        temp[0] = 'u'; seq_len = 1; i++;
                    }
                    break;
                }
                default:
                    temp[0] = (uint8_t)src[i++];
                    seq_len = 1;
                    break;
            }
        } else {
            // Raw UTF-8 sequence: determine full character length (1..4 bytes)
            uint8_t c = (uint8_t)src[i];
            if (c < 0x80)             seq_len = 1;
            else if ((c & 0xE0) == 0xC0) seq_len = 2;
            else if ((c & 0xF0) == 0xE0) seq_len = 3;
            else if ((c & 0xF8) == 0xF0) seq_len = 4;
            else { i++; continue; } // Skip invalid leading byte

            // Ensure all continuation bytes exist
            for (size_t k = 0; k < seq_len; k++) {
                if (src[i + k] == '\0') { seq_len = 0; break; }
                temp[k] = (uint8_t)src[i + k];
            }
            if (seq_len == 0) break;
            i += seq_len;
        }

        // Stop before splitting a multi-byte UTF-8 character across dst_size
        if (j + seq_len >= dst_size) {
            break;
        }
        for (size_t k = 0; k < seq_len; k++) {
            dst[j++] = (char)temp[k];
        }
    }

    dst[j] = '\0';
    return true;
}
