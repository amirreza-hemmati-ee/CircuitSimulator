#include "Circuit.h"

void Circuit::addComponent(std::unique_ptr<Component> comp) {
    components_.push_back(std::move(comp));
}

void Circuit::prepareSystem() noexcept {
    numNodes_ = 0;
    numExtra_ = 0;
    for (const auto& comp : components_) {
        numNodes_ = std::max(numNodes_, comp->getMaxNode());
        if (comp->hasExtraEquation()) {
            comp->setSourceIndex(numExtra_++);
        }
    }
}

void Circuit::buildSystem(double dt, const Vector& xPrev) {
    int N = numNodes_ + numExtra_;
    A_.assign(N, std::vector<double>(N, 0.0));
    B_.assign(N, 0.0);
    for (const auto& comp : components_) {
        comp->stamp(A_, B_, numNodes_, numExtra_, dt, xPrev);
    }
}