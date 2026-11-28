#pragma once

#include "dictionary.h"
#include "error.h"
#include "type.h"
#include "reg_and_stack.h"

#include <inttypes.h>

static inline void push(cell val) {
  if (SP >= Stack + StackSize) so();
  *SP++=val;}
static inline cell pop(void) {
  if (SP<=Stack) su();
  return *--SP;}
static inline void nest(void) {
  if (RP >= RStack + RStackSize) rso();
  RP++->ptr = IP;}
static inline void unnest(void) {
  if (RP <= RStack) rsu();
  IP=(--RP)->ptr;}

static inline void next(void) {
  W = IP++->ptr;
  if (!W || !W->fn) exit(1);
  W->fn();}

cell *allot(uint16_t count);
fn docol;
fn uncol;
fn literal;

fn print;

fn colon;
fn semicolon;
fn immediate;
