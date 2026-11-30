#pragma once

#include "Operation.h"
#include <vector>
#include <string>

bool idExists(const std::vector<Operation>& operations, int id);
void vvodOperation(Operation& operation, const std::vector<Operation>& operations);

void deleteOperation(std::vector<Operation>& operations, int id);

void pokazOperation(const Operation& operation);

int findOperationIndex(const std::vector<Operation>& operations, int id);

void editOperation(std::vector<Operation>& operations, int id);

void filterByCategory(const std::vector<Operation>& operations);

void filterByDate(const std::vector<Operation>& operations);;
