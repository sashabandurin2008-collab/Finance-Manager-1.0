#pragma once

#include "Operation.h"
#include <vector>

bool loadOperations(std::vector<Operation>& operations);

void saveOperations(const std::vector<Operation>& operations, bool canSave);