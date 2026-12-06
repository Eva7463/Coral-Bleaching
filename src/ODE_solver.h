#ifndef ODE_SOLVER_H
#define ODE_SOLVER_H

double ODE_solver(double A0, double r, double k, double T_threshold, double *T_table[], double dt, int n, double *A_table);

#endif