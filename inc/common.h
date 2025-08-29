#ifndef COMMON_H
#define COMMON_H

#include <smw_device.h>
#include <smw_keymgr.h>
#include <smw_osal.h>

int create_file(const unsigned char* filename, const unsigned char* data, unsigned int data_len);

#endif