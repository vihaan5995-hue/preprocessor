#define PI 3.14
#define SQUARE(x) ((x)*(x))
#define ADD(a, b) ((a)+(b))
#define TWO_PI (2*PI)
int main(void) {
    double r = PI;
    int s = SQUARE(5);
    int t = SQUARE(1+2);
    int u = ADD(SQUARE(2), 3);
    double d = TWO_PI;
    printf("PI is %f\n", PI);
    char *PIE = "x";
    return 0;
}