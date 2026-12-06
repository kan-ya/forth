#pragma once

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
static inline void rpush(cell val) {
    if (RP >= RStack + RStackSize) rso();
    *RP++=val; }
static inline cell rpop(void) {
  if (RP<=RStack) rsu();
  return *--RP; }
static inline void cpush(cell val) {
    if (CP >= CStack + CStackSize) cso();
    *CP++=val; }
static inline cell cpop(void) {
  if (CP<=CStack) csu();
  return *--CP;}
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
fn lit;

fn print;

fn comma;

fn lparen;
fn lbracket;
fn rbracket;
fn colon;
fn semicolon;
fn immediate;

fn branch;
fn branch_if_zero;

fn forth_if;
fn forth_then;
fn forth_else;

fn get_xt;
fn tail_call;

fn display_stack;
fn depth;

fn dup;
fn drop;
fn swap;
fn over;

fn add;
fn sub;
fn mul;
fn divi;

fn is_zero;
fn invert;
fn and;
fn or;
fn xor;

fn gt;
fn gte;
fn lt;
fn lte;
