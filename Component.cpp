#include "Component.h"

Component::Component(std::string name, int nodeA, int nodeB, ComponentType type)
    : name_(std::move(name)), nodeA_(nodeA), nodeB_(nodeB), type_(type) {}

Resistor::Resistor(std::string name, int nodeA, int nodeB, double resistance)
    : Component(std::move(name), nodeA, nodeB, ComponentType::RESISTOR), resistance_(resistance) {}

void Resistor::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    double g = 1.0 / resistance_;
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    if (nodeA_ > 0) {
        A[i][i] += g;
        if (nodeB_ > 0) A[i][j] -= g;
    }
    if (nodeB_ > 0) {
        A[j][j] += g;
        if (nodeA_ > 0) A[j][i] -= g;
    }
}

VoltageSource::VoltageSource(std::string name, int nodeA, int nodeB, double voltage)
    : Component(std::move(name), nodeA, nodeB, ComponentType::VOLTAGE_SOURCE), voltage_(voltage) {}

void VoltageSource::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    int idx = numNodes + sourceIndex_;
    if (nodeA_ > 0) {
        A[i][idx] += 1.0;
        A[idx][i] += 1.0;
    }
    if (nodeB_ > 0) {
        A[j][idx] -= 1.0;
        A[idx][j] -= 1.0;
    }
    B[idx] += voltage_;
}

CurrentSource::CurrentSource(std::string name, int nodeA, int nodeB, double current)
    : Component(std::move(name), nodeA, nodeB, ComponentType::CURRENT_SOURCE), current_(current) {}

void CurrentSource::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    if (nodeA_ > 0) B[i] -= current_;
    if (nodeB_ > 0) B[j] += current_;
}

Capacitor::Capacitor(std::string name, int nodeA, int nodeB, double capacitance)
    : Component(std::move(name), nodeA, nodeB, ComponentType::CAPACITOR), capacitance_(capacitance) {}

void Capacitor::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    if (dt <= 0.0) return;
    double Geq = capacitance_ / dt;
    double vPrev = (nodeA_ > 0 ? xPrev[nodeA_ - 1] : 0.0) - (nodeB_ > 0 ? xPrev[nodeB_ - 1] : 0.0);
    double Ieq = Geq * vPrev;
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    if (nodeA_ > 0) {
        A[i][i] += Geq;
        if (nodeB_ > 0) A[i][j] -= Geq;
        B[i] += Ieq;
    }
    if (nodeB_ > 0) {
        A[j][j] += Geq;
        if (nodeA_ > 0) A[j][i] -= Geq;
        B[j] -= Ieq;
    }
}

Inductor::Inductor(std::string name, int nodeA, int nodeB, double inductance)
    : Component(std::move(name), nodeA, nodeB, ComponentType::INDUCTOR), inductance_(inductance) {}

void Inductor::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    if (dt <= 0.0) return;
    double r = inductance_ / dt;
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    int idx = numNodes + sourceIndex_;
    if (nodeA_ > 0) {
        A[i][idx] += 1.0;
        A[idx][i] += 1.0;
    }
    if (nodeB_ > 0) {
        A[j][idx] -= 1.0;
        A[idx][j] -= 1.0;
    }
    A[idx][idx] -= r;
    double iPrev = xPrev[idx];
    B[idx] -= r * iPrev;
}

VCVS::VCVS(std::string name, int nodeA, int nodeB, int cntrlA, int cntrlB, double gain)
    : Component(std::move(name), nodeA, nodeB, ComponentType::VCVS), cntrlA_(cntrlA), cntrlB_(cntrlB), gain_(gain) {}

void VCVS::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    int cA = cntrlA_ - 1;
    int cB = cntrlB_ - 1;
    int idx = numNodes + sourceIndex_;
    if (nodeA_ > 0) {
        A[i][idx] += 1.0;
        A[idx][i] += 1.0;
    }
    if (nodeB_ > 0) {
        A[j][idx] -= 1.0;
        A[idx][j] -= 1.0;
    }
    if (cntrlA_ > 0) A[idx][cA] -= gain_;
    if (cntrlB_ > 0) A[idx][cB] += gain_;
}

VCCS::VCCS(std::string name, int nodeA, int nodeB, int cntrlA, int cntrlB, double gm)
    : Component(std::move(name), nodeA, nodeB, ComponentType::VCCS), cntrlA_(cntrlA), cntrlB_(cntrlB), gm_(gm) {}

void VCCS::stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const {
    int i = nodeA_ - 1;
    int j = nodeB_ - 1;
    int cA = cntrlA_ - 1;
    int cB = cntrlB_ - 1;
    if (nodeA_ > 0) {
        if (cntrlA_ > 0) A[i][cA] += gm_;
        if (cntrlB_ > 0) A[i][cB] -= gm_;
    }
    if (nodeB_ > 0) {
        if (cntrlA_ > 0) A[j][cA] -= gm_;
        if (cntrlB_ > 0) A[j][cB] += gm_;
    }
}