/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file file_ops.c
 * @brief File operations utility functions
 *
 * This file contains utility functions for file operations including
 * reading from files, creating/writing files, and deleting files.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "file_ops.h"

/**
 * @brief Read data from a file into a buffer
 * @param[in] filename Path to the file to read from
 * @param[in,out] buffer_len Size of the buffer in bytes. If buffer_len is provided
 *                           the file size will be matched with it
 * @return Pointer to allocated buffer containing file data on success, NULL on failure
 */
unsigned char *read_file(const char *filename, size_t *buffer_len)
{
    // Read data from file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        print_error("ERROR: Failed to open file \"%s\" for writing", filename);
        return NULL;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);

    // If buffen_len is non-zero then buffer_len should be same as file size
    if (*buffer_len && file_size && file_size != *buffer_len) {
        print_error("ERROR: File size 0x%lX mismatches buffer length 0x%lX\n", file_size, *buffer_len);
        fclose(file);
        return NULL;
    }
    rewind(file);
    
    // Allocate buffer with file data of size file_size
    unsigned char *buffer = malloc(file_size);
    if (!buffer) {
        print_error("ERROR: Failed to allocate buffer of size 0x%lX\n", file_size);
        fclose(file);
        return NULL;
    }
    
    size_t bytes_read = fread(buffer, 1, file_size, file);
    fclose(file);
    if (file_size != bytes_read) {
        print_error("ERROR: Failed to read file to buffer\n");
        FREE(buffer);
        return NULL;
    }

    *buffer_len = file_size;

    return buffer;
}


/**
 * @brief Create a file and write buffer data to it
 * @param[in] filename Path to the file to create
 * @param[in] buffer Buffer containing data to write to the file
 * @param[in] buffer_len Size of the buffer in bytes
 * @return 0 on success, -1 on failure
 */
int create_file(const char *filename, const unsigned char *buffer, unsigned int buffer_len)
{
	// Write data to file
    FILE *file = fopen(filename, "wb");
    if (!file) {
        print_error("ERROR: Failed to open file \"%s\" for writing", filename);
        return -1;
    }

    size_t bytes_written = fwrite(buffer, 1, buffer_len, file);
    fclose(file);

    if (bytes_written != buffer_len) {
        print_error("ERROR: Failed to write buffer to file\n");
        return -1;
    }

	return 0;
}


/**
 * @brief Delete a file from the filesystem
 * 
 * @param[in] filename Path to the file to be deleted
 * @return int 0 on success, -1 on failure
 */
int delete_file(const char *filename) {
    if (filename == NULL) {
        return -1;
    }
    
    if (remove(filename) != 0) {
        return -1;
    }
    
    return 0;
}
