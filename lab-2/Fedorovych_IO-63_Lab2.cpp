#include <stdio.h>

int main()
{
    double pi, x, a, c, s, p, result;
    int n, i, j;
    long long ops = 0;

    printf("Vvedit n: ");
    n = 0;
    scanf("%d", &n);
    if (n < 1)
    {
        printf("Pomyilka vvodu!\n");
        return 1;
    }

    pi = 3.14159265358979;
    x = 1.0 / 3.0;
    a = (pi + 2 * x) * (pi + 2 * x);
    c = 4 * pi * pi;
    p = 1;
    ops = ops + 13;

    ops = ops + 1;
    for (i = 1; i <= n; i++)
    {
        s = 0;
        ops = ops + 1;

        ops = ops + 1;
        for (j = 1; j <= i; j++)
        {
            s = s + (2 * j - 1);
            ops = ops + 4;
            ops = ops + 2;
        }
        ops = ops + 1;

        p = p * (1 - a / (c * s));
        ops = ops + 5;
        ops = ops + 2;
    }
    ops = ops + 1;

    result = a / 4 * p * p;
    ops = ops + 4;

    printf("P = %.7lf\n", result);
    printf("Operations = %lld\n", ops);
    return 0;
}