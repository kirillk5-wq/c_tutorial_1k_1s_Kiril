#ifndef FUNCTIONS_H
#define FUNCTIONS_H

double f(double x);

double leftRectangles(double a, double b, double eps, int* n);
double rightRectangles(double a, double b, double eps, int* n);
double middleRectangles(double a, double b, double eps, int* n);

double trapezoids(double a, double b, double eps, int* n);
double simpson(double a, double b, double eps, int* n);

double exactIntegral(double a, double b);

#endif