#ifndef FUNCTIONS_H
#define FUNCTIONS_H

double f(double x);
double df(double x);

double bisection(double a, double b, double eps, int* iterations);

double simpleIteration(double x0, double eps, int* iterations);

double chord(double a, double b, double eps, int* iterations);

double newton(double x0, double eps, int* iterations);

double secant(double x0, double x1, double eps, int* iterations);

#endif