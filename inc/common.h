
/*
 * Copyright 2025 NXP
 * 
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file common.h
 * @brief Common definitions and utilities for SMW apps framework
 */

#ifndef COMMON_H
#define COMMON_H

#define DEBUG

#ifdef DEBUG
#define print_debug(...) printf(__VA_ARGS__)
#else
#define print_debug(...) 
#endif

#define print_error(...)  fprintf(stderr, ##__VA_ARGS__)

#define FREE(x)             do { \
                                if(NULL != x) { \
                                    free(x); \
                                    x = NULL; \
                                } \
                            } while(0)

#define FCLOSE(x)           do { \
                                if(NULL != x) { \
                                    fclose(x); \
                                    x = NULL; \
                                } \
                            } while(0)

#endif /* COMMON_H */
