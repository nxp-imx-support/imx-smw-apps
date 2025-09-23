/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file file_ops.h
 * @brief File operations interface
 * 
 * This header provides function declarations for basic file operations
 * including file creation and deletion.
 */


#ifndef FILE_OPS_H
#define FILE_OPS_H

#include "common.h"

// Function declarations for file operations
unsigned char *read_file(const char *filename, size_t *buffer_len);
int create_file(const char *filename, const unsigned char *buffer, unsigned int buffer_len);
int delete_file(const char *filename);

#endif // FILE_OPS_H
