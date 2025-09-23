/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file key_mgmt.h
 * @brief Key management interface for SMW test framework
 * 
 * This header file provides the key management functionality 
 * for the SMW test framework, including key generation, storage,
 * and retrieval operations.
 * 
 */
 
#ifndef SMW_KEY_MGR_H
#define SMW_KEY_MGR_H

// #include "common.h"
#include <smw_keymgr.h>

#include "common.h"

int get_die_attest_pub_key(unsigned char *pub_key_buff, size_t key_size);

#endif // SMW_KEY_MGR_H
