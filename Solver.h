#ifndef SOLVER_H
#define SOLVER_H

#include <vector>
#include <stdexcept>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

class Solver {
public:
    static Vector solve(Matrix A, Vector B);
};

#endif