#pragma once
#include "common.h"

bool consume(char* op);

void expect(char op);

int expect_number();

//bool consume_number();

Token *tokenize();

bool at_eof();
