#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "IR.h"

class Optimizer {
public:
    Optimizer();
    ~Optimizer();

    void optimize(IR& ir);

private:
    void constantFolding(IR& ir);
    void deadCodeElimination(IR& ir);
    void loopOptimization(IR& ir);
    void inlineFunctions(IR& ir);
};

#endif // OPTIMIZER_H