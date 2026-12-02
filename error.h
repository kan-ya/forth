#pragma once

#include <stdio.h>
#include <stdlib.h>

static inline void so(void) {
    printf("stack overflow\n");
    exit(1);}
static inline void su(void) {
    printf("stack underflow\n");
    exit(1);}
static inline void rso(void) {
    printf("return stack overflow\n");
    exit(1);}
static inline void rsu(void) {
    printf("return stack underflow\n");
    exit(1);}
static inline void cso(void) {
    printf("contorol stack overflow\n");
    exit(1);}
static inline void csu(void) {
    printf("contorol stack underflow\n");
    exit(1);}
static inline void oom(void) {
    printf("out of memory\n");
    exit(1);}
static inline void tls(void) {
    printf("too long string\n");
    exit(1);}
static inline void ao(void) {
    printf("arithmetic overflow\n");
    exit(1);}
static inline void au(void) {
    printf("arithmetic underflow\n");
    exit(1);}
static inline void zd(void) {
    printf("zero division\n");
    exit(1);}
