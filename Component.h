#ifndef COMPONENT_H
#define COMPONENT_H

#include <string>
#include <vector>
#include <memory>
#include <algorithm>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

enum class ComponentType { RESISTOR, VOLTAGE_SOURCE, CURRENT_SOURCE, CAPACITOR, INDUCTOR, VCVS, VCCS };

class Component {
public:
    Component(std::string name, int nodeA, int nodeB, ComponentType type);
    virtual ~Component() = default;

    [[nodiscard]] const std::string& getName() const noexcept { return name_; }
    [[nodiscard]] int getNodeA() const noexcept { return nodeA_; }
    [[nodiscard]] int getNodeB() const noexcept { return nodeB_; }
    [[nodiscard]] ComponentType getType() const noexcept { return type_; }

    [[nodiscard]] virtual int getMaxNode() const noexcept { return std::max(nodeA_, nodeB_); }
    [[nodiscard]] virtual bool hasExtraEquation() const noexcept { return false; }
    virtual void setSourceIndex(int idx) noexcept {}
    virtual void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const = 0;

protected:
    std::string name_;
    int nodeA_;
    int nodeB_;
    ComponentType type_;
};

class Resistor : public Component {
public:
    Resistor(std::string name, int nodeA, int nodeB, double resistance);
    [[nodiscard]] double getResistance() const noexcept { return resistance_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    double resistance_;
};

class VoltageSource : public Component {
public:
    VoltageSource(std::string name, int nodeA, int nodeB, double voltage);
    [[nodiscard]] double getVoltage() const noexcept { return voltage_; }
    [[nodiscard]] bool hasExtraEquation() const noexcept override { return true; }
    void setSourceIndex(int idx) noexcept override { sourceIndex_ = idx; }
    [[nodiscard]] int getSourceIndex() const noexcept { return sourceIndex_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    double voltage_;
    int sourceIndex_ = -1;
};

class CurrentSource : public Component {
public:
    CurrentSource(std::string name, int nodeA, int nodeB, double current);
    [[nodiscard]] double getCurrent() const noexcept { return current_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    double current_;
};

class Capacitor : public Component {
public:
    Capacitor(std::string name, int nodeA, int nodeB, double capacitance);
    [[nodiscard]] double getCapacitance() const noexcept { return capacitance_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    double capacitance_;
};

class Inductor : public Component {
public:
    Inductor(std::string name, int nodeA, int nodeB, double inductance);
    [[nodiscard]] double getInductance() const noexcept { return inductance_; }
    [[nodiscard]] bool hasExtraEquation() const noexcept override { return true; }
    void setSourceIndex(int idx) noexcept override { sourceIndex_ = idx; }
    [[nodiscard]] int getSourceIndex() const noexcept { return sourceIndex_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    double inductance_;
    int sourceIndex_ = -1;
};

class VCVS : public Component {
public:
    VCVS(std::string name, int nodeA, int nodeB, int cntrlA, int cntrlB, double gain);
    [[nodiscard]] int getMaxNode() const noexcept override { return std::max({nodeA_, nodeB_, cntrlA_, cntrlB_}); }
    [[nodiscard]] bool hasExtraEquation() const noexcept override { return true; }
    void setSourceIndex(int idx) noexcept override { sourceIndex_ = idx; }
    [[nodiscard]] int getSourceIndex() const noexcept { return sourceIndex_; }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    int cntrlA_;
    int cntrlB_;
    double gain_;
    int sourceIndex_ = -1;
};

class VCCS : public Component {
public:
    VCCS(std::string name, int nodeA, int nodeB, int cntrlA, int cntrlB, double gm);
    [[nodiscard]] int getMaxNode() const noexcept override { return std::max({nodeA_, nodeB_, cntrlA_, cntrlB_}); }
    void stamp(Matrix& A, Vector& B, int numNodes, int numExtra, double dt, const Vector& xPrev) const override;
private:
    int cntrlA_;
    int cntrlB_;
    double gm_;
};

#endif