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
void ft_ft(int *j, char *str, int i)
{
    int n = 0;
    while (*j < i)
    {
        if(str[*j] == -3)
        {
            ;
        }
        if (str[*j] != -3 && (str[*j+1] == -2 || str[*j+1] == -1) && str[*j+2] == -3)
        {
            n = *j;
            if(str[*j+1] == -2)
            {
                str[*j] = str[n] / str[*j + 2];
            }
            else if (str[*j+1] == -1)
        }
        else
        {
            if(str[*j+1] == -5 && str[*j] != -3)
                str[*j+2] = str[*j] - str[*j+2];
            else if(str[*j+1] == -6 && str[*j] != -3)
                str[*j + 2] = str[*j] + str[*j+2];
            *j = *j + 2;
        }
    }
}

int main(int ac, char *av[])
{
    int j;
    int i;
    int a;
    int n;
    int str[ft_strlen(av[1])];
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


    while (j < n)
    {
        if (str1[j + 1])
    }

    j = 0;
    while (j < n)
    {
        if ((str1[j + 1] != -1 && str1[j + 1] != -2) || ((str1[j + 1] == -1 || str1[j + 1] == -2) && str1[j + 2] == -3))
        {
            str[i] = str1[j];
            i++;
        }
        else
        {
            if (str1[j + 1] == -1) // '*'
                str1[j + 2] = str1[j] * str1[j + 2];
            else if (str1[j + 1] == -2) // '/'
                str1[j + 2] = str1[j] / str1[j + 2];
            j++;
        }
        j++;
    }
    j = 0;
    int n = 0;
    while (j < i)
    {
        if (str[i] != -3 && (str[i+1] == -2 || str[i+1] == -1) && str[i+2] == -3)
        {
            


        }
        else
        {
            if(str[i+1] == -5 && str[i] != -3)
                str[i+2] = str[i] - str[i+2];
            else if(str[i+1] == -6 && str[i] != -3)
                str[i+2] = str[i] + str[i+2];
        }
    }

    // int n = 0;
    int t = 0;
    j = 0;
    while (j < i)
    {
        if ((str[j + 1] == -1 || str[j + 1] == -2) && str[j + 2] == -3)
        {
            if(str[j + 2] == -3)
            {
                t = j + 3;
                while(str[t] != -4)
                {
                    if (str[t + 1] == -5) // '-'
                        str[t + 2] = str[t] - str[t + 2];
                    else if (str[t + 1] == -6) // '+'
                        str[t + 2] = str[t] + str[t + 2];
                    t = t + 2;
                }
                t++;
            }
            str[t] = str[t - 1];
            j = t;
        }
        else
        {
            // if(str[j] == -3 || str[j] == -4) // '(' ||
            //     j--;
            if (str[j + 1] == -5) // '-'
                str[j + 2] = str[j] - str[j + 2];
            else if (str[j + 1] == -6) // '+'
                str[j + 2] = str[j] + str[j + 2];
            j = j + 2;
        }
    }
    printf("////%d\n",str[j]);
    // j = 0;
    // while(j < i)
    // {
    //     printf("%d\n",str[j]);
    //     j++;
    // }
}
