#ifndef CIRCUIT_H
#define CIRCUIT_H

#include "Component.h"
#include <vector>
#include <memory>
#include <string>

class Circuit {
public:
    void addComponent(std::unique_ptr<Component> comp);
    void prepareSystem() noexcept;
    void buildSystem(double dt, const Vector& xPrev);
    [[nodiscard]] int getNumNodes() const noexcept { return numNodes_; }
    [[nodiscard]] int getNumExtra() const noexcept { return numExtra_; }
    [[nodiscard]] const Matrix& getMatrixA() const noexcept { return A_; }
    [[nodiscard]] const Vector& getVectorB() const noexcept { return B_; }
    [[nodiscard]] const std::vector<std::unique_ptr<Component>>& getComponents() const noexcept { return components_; }

private:
    std::vector<std::unique_ptr<Component>> components_;
    Matrix A_;
    Vector B_;
    int numNodes_ = 0;
    int numExtra_ = 0;
};

#endif