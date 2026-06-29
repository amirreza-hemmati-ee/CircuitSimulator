#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <limits>
#include "Component.h"
#include "Circuit.h"
#include "Solver.h"

void printStep(double t, const Vector& x, int numNodes, int numExtra, const Circuit& circuit) {
    std::cout << "t = " << std::fixed << std::setprecision(6) << t << "\n";
    std::cout << "Node Voltages:\n";
    for (int i = 1; i <= numNodes; ++i) {
        std::cout << "  V(" << i << ") = " << x[i-1] << " V\n";
    }
    std::cout << "Branch currents:\n";
    for (const auto& comp : circuit.getComponents()) {
        if (comp->getType() == ComponentType::VOLTAGE_SOURCE) {
            int idx = dynamic_cast<const VoltageSource&>(*comp).getSourceIndex();
            std::cout << "  I(" << comp->getName() << ") = " << x[numNodes + idx] << " A\n";
        } else if (comp->getType() == ComponentType::INDUCTOR) {
            int idx = dynamic_cast<const Inductor&>(*comp).getSourceIndex();
            std::cout << "  I(" << comp->getName() << ") = " << x[numNodes + idx] << " A\n";
        } else if (comp->getType() == ComponentType::VCVS) {
            int idx = dynamic_cast<const VCVS&>(*comp).getSourceIndex();
            std::cout << "  I(" << comp->getName() << ") = " << x[numNodes + idx] << " A\n";
        }
    }
    std::cout << "------------------------\n";
}

int main() {
    Circuit circuit;
    std::cout << "Transient MNA Simulator with Dependent Sources\n";
    std::cout << "Commands:\n";
    std::cout << "  R/V/I/C/L  name  n+  n-  value\n";
    std::cout << "  E          name  n+  n-  nc+  nc-  gain  (VCVS)\n";
    std::cout << "  G          name  n+  n-  nc+  nc-  gm    (VCCS)\n";
    std::cout << "  tran       tstop  dt\n";
    std::cout << "  exit\n\n";

    std::string cmd;
    while (true) {
        std::cout << ">> ";
        if (!(std::cin >> cmd)) break;
        if (cmd == "exit") break;

        if (cmd == "R" || cmd == "V" || cmd == "I" || cmd == "C" || cmd == "L") {
            std::string name;
            int nA, nB;
            double value;
            if (!(std::cin >> name >> nA >> nB >> value)) {
                std::cerr << "Invalid input\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (nA < 0 || nB < 0) {
                std::cerr << "Nodes must be >= 0\n";
                continue;
            }
            if (cmd == "R") circuit.addComponent(std::make_unique<Resistor>(name, nA, nB, value));
            else if (cmd == "V") circuit.addComponent(std::make_unique<VoltageSource>(name, nA, nB, value));
            else if (cmd == "I") circuit.addComponent(std::make_unique<CurrentSource>(name, nA, nB, value));
            else if (cmd == "C") circuit.addComponent(std::make_unique<Capacitor>(name, nA, nB, value));
            else if (cmd == "L") circuit.addComponent(std::make_unique<Inductor>(name, nA, nB, value));
        }
        else if (cmd == "E" || cmd == "G") {
            std::string name;
            int nA, nB, ncA, ncB;
            double value;
            if (!(std::cin >> name >> nA >> nB >> ncA >> ncB >> value)) {
                std::cerr << "Invalid dependent source input\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (nA < 0 || nB < 0 || ncA < 0 || ncB < 0) {
                std::cerr << "Nodes must be >= 0\n";
                continue;
            }
            if (cmd == "E") circuit.addComponent(std::make_unique<VCVS>(name, nA, nB, ncA, ncB, value));
            else if (cmd == "G") circuit.addComponent(std::make_unique<VCCS>(name, nA, nB, ncA, ncB, value));
        }
        else if (cmd == "tran") {
            double tstop, dt;
            if (!(std::cin >> tstop >> dt) || dt <= 0.0 || tstop <= 0.0) {
                std::cerr << "Invalid time parameters\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            circuit.prepareSystem();
            int TotalSize = circuit.getNumNodes() + circuit.getNumExtra();
            Vector xPrev(TotalSize, 0.0);

            for (double t = dt; t <= tstop + 1e-12; t += dt) {
                circuit.buildSystem(dt, xPrev);
                try {
                    Vector x = Solver::solve(circuit.getMatrixA(), circuit.getVectorB());
                    printStep(t, x, circuit.getNumNodes(), circuit.getNumExtra(), circuit);
                    xPrev = x;
                } catch (const std::exception& e) {
                    std::cerr << "Execution Error: " << e.what() << "\n";
                    break;
                }
            }
        }
        else {
            std::cerr << "Unknown command\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return 0;
}