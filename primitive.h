#pragma once

void reset_control_stack(void);

typedef void fn(void);

fn bye;

fn lit;
fn comma;
fn lparen;
fn lbracket;
fn rbracket;

fn print_stack;
fn print;

fn docol;
fn uncol;
fn colon;
fn semicolon;

fn branch_if_zero;
fn branch;
fn forth_if;
fn forth_then;
fn forth_else;

fn get_xt;
fn compile_xt;
fn execute;
fn tail_call;

fn include;

fn dup;
fn swap;
fn drop;
fn over;

fn add;
fn sub;
fn mul;

fn lt;
