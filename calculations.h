#pragma once

#include "Operation.h"
#include <vector>

long long raschetBalansa(const std::vector<Operation>& operations);

long long raschetDohoda(const std::vector<Operation>& operations);

int poluchitKolichestvoDohodnyhOperaciy(const std::vector<Operation>& operations);

long long raschetRashod(const std::vector<Operation>& operations);

int poluchitKolichestvoRashodnyhOperaciy(const std::vector<Operation>& operations);