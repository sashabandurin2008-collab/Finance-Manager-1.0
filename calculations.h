#pragma once

#include "Operation.h"
#include <vector>

double raschetBalansa(const std::vector<Operation>& operations);

double raschetDohoda(const std::vector<Operation>& operations);

int poluchitKolichestvoDohodnyhOperaciy(const std::vector<Operation>& operations);

double raschetRashod(const std::vector<Operation>& operations);

int poluchitKolichestvoRashodnyhOperaciy(const std::vector<Operation>& operations);