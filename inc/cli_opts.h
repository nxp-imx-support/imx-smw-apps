/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file cli_opts.h
 * @brief Command line interface options definitions and structures
 *
 * This header file contains the definitions for command line option parsing
 * including option structures for device management and key management
 * interfaces using getopt functionality.
 */


#ifndef CLI_OPTS_H
#define CLI_OPTS_H

#include <stdlib.h>
#include <getopt.h>

#include "common.h"

#define MAX_FILENAME_CHARS  256U
typedef struct cli_options {
    char in_nonce_filename[MAX_FILENAME_CHARS];
    char out_filename[MAX_FILENAME_CHARS];
//     bool verbose;
//     bool help;
//     bool debug;
} cli_options_t;

// Structure for all top-level SMW interfaces
typedef enum {
    IF_NONE,
    IF_DEV_MGMT,
    IF_KEY_MGMT
} interface_t;

// Structure for all possible operations within interfaces
typedef enum {
    OP_NONE,
    OP_UUID,
    OP_LIFECYCLE,
    OP_DEV_ATTEST_DATA,
    OP_DIE_ATTEST_PUB_KEY
} operation_t;

#define VALIDATE_SINGLE_OPERATION() \
                                    do { \
                                        if (operation != OP_NONE) { \
                                            print_error("ERROR: Multiple operations specified\n"); \
                                            return EXIT_FAILURE; \
                                        } \
                                    } while(0)


operation_t parse_cli_options(int argc, char **argv, struct cli_options *opts);
void print_usage(const char *prog_name);

#endif /* CLI_OPTS_H */
