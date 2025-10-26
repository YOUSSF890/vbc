#include <stdio.h>
#include <stdlib.h>

int ft_strcick(char *str, char c)
{
    int i = 0;
    while (str[i])
    {
        if (str[i] == c)
            return (-1);
        i++;
    }
    return (1);
}

int ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return (i);
}

int ft_ok(int *str, int *j, int n)
{
    int *ch = malloc(sizeof(int) * n);//int *ch;
    int *nh = malloc(sizeof(int) * n);//int *nh;
    if (!ch || !nh) // add
        return (0);
    int i = 0;
    int a = 0;
    int t = 0;
    while (*j < n)
    {
        if (str[*j] == -4 || str[*j] == -3)
            break ;
        ch[i] = str[*j];
        i++;
        *j++;
    }
    n = i;
    i = 0;
    a = 0;
    while (i < n)
    {
        if ((ch[i + 1] == -1 || ch[i + 1] == -2) && (ch[i] >= 0 && ch[i] <= 0) && (ch[i + 2] >= 0 && ch[i + 2] <= 0))
        {
            if (ch[i + 1] == -1)
            {
                ch[i + 2] = ch[i] * ch[i + 2];
            }
            else if(ch[i + 1] == -2)
            {
                ch[i + 2] = ch[i] / ch[i + 2];  // *
            }
            i = i + 2;
            if(i == n)
                nh[a++] = ch[i];
        }
        else
        {
            nh[a] = ch[i];
            i++;
            a++;
        }
    }
    // i = 0;
    // // t = nh[0]; // add
    // while (i <= a)
    // {
    //     if ((nh[i + 1] == -5) && (i + 2 < a)) //(nh[i] >= 0 && nh[i] <= 0) && (nh[i + 2] >= 0 && nh[i + 2] <= 0)
    //         t +=nh[i] - nh[i + 2];
    //     else if ((nh[i + 1] == -6) && (i + 2 < a)) // && (nh[i] >= 0 && nh[i] <= 0) && (nh[i + 2] >= 0 && nh[i + 2] <= 0)
    //         t +=nh[i] + nh[i + 2];
    //     i = i + 3;
    // }
    // return (t);
     i = 0;
    t = nh[0];
    while (i < a)
    {
        if (nh[i + 1] == -5 && (i + 2 < a))
            t -= nh[i + 2];
        else if (nh[i + 1] == -6 && (i + 2 < a))
            t += nh[i + 2];
        i += 2;
    }

    free(ch);
    free(nh);
    return (t);
}

int ft_ft(int *str, int *j, int n)
{
    int a = 0;
    while (*j < n) // while (str[*j])
    {
        *j++;
        if (str[*j] == -4)
            break ;
        if (str[*j] != -3)
            a += ft_ok(str, j, n);
        if(str[*j] == -3)
            a += ft_ft(str, j, n);
    }
    *j++;
    return (a);
}

int main(int ac, char *av[])
{
    int j;
    int i;
    int n;
    int t = 0;
    int str1[ft_strlen(av[1])];
    j = 0;
    i = 0;
    while (av[1][j])
    {
        if (av[1][j] == '*')
            str1[j] = -1;
        else if (av[1][j] == '/')
            str1[j] = -2;
        else if (av[1][j] == '(')
            str1[j] = -3;
        else if (av[1][j] == ')')
            str1[j] = -4;
        else if (av[1][j] == '-')
            str1[j] = -5;
        else if (av[1][j] == '+')
            str1[j] = -6;
        else
            str1[j] = av[1][j] - 48;
        j++;
    }
    n = j;
    j = 0;
    while (j < n)
    {
        if (str1[j] == -3)
        {
            t += ft_ft(str1 , &j, n);
        }
        else
            t += ft_ok(str1, &j, n);
        j++;
    }
    printf("Result = %d\n", t);
    return (0);
}