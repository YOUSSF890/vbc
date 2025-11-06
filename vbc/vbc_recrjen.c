#include <stdio.h>
#include <stdlib.h>

typedef struct str{

    int m;
    int n;

} name;


void calcili(int *str2, name *tn,int *str1);
int ft_call(int *str, name *tn, int *j);
int ft_add(int *str, name *tn, int *j);
void ft_ji(int *t, name *tn, int *str, int *j);
int ft_plus(int *str, name *tn, int *j);
int ft_asterisk(int *str, name *tn,int *j);
int digit(char c);

int ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return (i);
}

int digit(char c)
{
    c = c - '0';
    if (c <= 9 && c >= 0)
        return (1);
    return (0);
}

int ft_pf(char c)
{
    if (c == '*' || c == '+')
        return (1);
    return (0);
}

int prasin(char *str)
{
    int i;
    int n;
    int m;

    i = 0;
    m = 0;
    n = ft_strlen(str);
    while (str[i])
    {
        if (!ft_pf(str[i]) && !digit(str[i]) && str[i] != '(' && str[i] != ')')
            return (printf("eroor1\n"),1);
        else if (i + 1 < n && ft_pf(str[i]) && ft_pf(str[i + 1]))
            return (printf("eroor2\n"),1);
        else if (i + 1 < n && ft_pf(str[i]) &&  str[i + 1] == ')')
            return (printf("eroor3\n"),1);
        else if (i + 1 < n && str[i] == '(' && ft_pf(str[i + 1]))
            return (printf("eroor4\n"),1);
        else if (i + 1 < n && ((str[i] == ')' && str[i + 1] == '(')
            || (str[i] == '(' && str[i + 1] == ')')))
            return (printf("eroor5\n"),1);
        else if (i + 1 < n && digit(str[i]) && digit(str[i + 1]))
            return (printf("eroor6\n"),1);
        else if (ft_pf(str[i]) && str[i + 1] == '\0')
            return (printf("eroor7\n"),1);
        else if (str[i] == '(')
            m++;
        else if (str[i] == ')')
            m--;
        i++;
    }
    if (m != 0)
        return (printf("eroor8\n"),1);
    return (0);
}

int stor(char *src, int *str1)
{
    int j;

    j = 0;
    while (src[j])
    {
        if (src[j] == '*')
            str1[j] = -1;
        else if (src[j] == '(')
            str1[j] = -3;
        else if (src[j] == ')')
            str1[j] = -4;
        else if (src[j] == '+')
            str1[j] = -6;
        else if (src[j] >= '0' && src[j] <= '9')
            str1[j] = src[j] - '0';
        else
        {
            printf("Error: invalid character '%c'\n", src[j]);
            return (0);
        }
        j++;
    }
    return (j);
}

int ft_asterisk(int *str, name *tn, int *j)
{
    int t;
    int a;
    int b;

    b = 1;

    a = str[(*j)++];
    (*j)++;

    if (str[*j] == -3)
        b = ft_call(str, tn, j);
    else if ((*j) + 1 < tn->n && str[*j + 1] == -1)
        b = ft_asterisk(str, tn, j);
    else if (*j + 1 < tn->n && str[*j + 1] == -4)
    {
        tn->m--;
        b = str[(*j)++];
    }
    else
        b = str[(*j)++];
    return (a * b);
}

int ft_plus(int *str, name *tn, int *j)
{
    int t;
    int a;
    int b;

    a = str[(*j)++];
    (*j)++;

    if (str[*j] == -3)
        b = ft_call(str, tn,j);
    else if (*j + 1 < tn->n && str[*j + 1] == -1)
        b = ft_asterisk(str, tn, j);
    else if (*j + 1 < tn->n && str[*j + 1] == -6)
        b = ft_plus(str, tn, j);
    else if (*j + 1 < tn->n && str[*j + 1] == -4)
    {
        tn->m--;
        b = str[(*j)++];
    }
    else
       b = str[(*j)++];

    return (a + b);
}


int ft_add(int *str, name *tn, int *j)
{
    int t;

    t = 0;

    if (str[*j + 1] == -6) // +
        t = ft_plus(str, tn, j);
    else if (*j + 1 < tn->n && str[*j + 1] == -1)
        t = ft_asterisk(str, tn, j);
    else if (str[*j + 1] == -4)
    {
        tn->m--;
        t = str[(*j)++];
    }
    return (t);
}


int ft_call(int *str, name *tn, int *j)
{
    int t;

    (*j)++;
    tn->m++;
    t = 0;
    if (str[*j] == -3)
        t = ft_call(str, tn,j);
    else
    {
        t = ft_add(str, tn, j);
        while (tn->m != 0)
        {
            if (str[*j] == -4)
            {
                str[*j] = t;
                t = ft_add(str, tn, j);
            }
        }
    }
    return (t);
}


void calcili(int *str2, name *tn,int *str1)
{
    int j;
    int i;
    int t;

    j = 0;
    i = 0;
    while (j < tn->n)
    {
        if (str1[j] == -3)
        {
            t = ft_call(str1, tn, &j);
            str2[i] = t;
        }
        else
            str2[i] = str1[j];
        i++;
        j++;
    }
    tn->n = i;
}



int main(int ac, char *av[])
{
    int str1[ft_strlen(av[1]) + 1];
    int str2[ft_strlen(av[1]) + 1];
    int j;
    
    name *tn = malloc(sizeof(name)); 
    if (!tn)
    {
        perror("malloc");
        return 1;
    }
    tn->m = 0;
    tn->n = 0;
    if (ac != 2)
    {
        printf("Usage: ./min \"(1+2)*(3+4)\"\n");
        return (1);
    }
    j = 0;
    if (prasin(av[1]))
        return (1);
    tn->n = stor(av[1],str1);   
    if (tn->n == 0)
        return (1);
    
    calcili(str2, tn, str1);
    int i = 0;
    while (i < 10)
    {
        printf("kkkkk %d\n", str2[i]);
        i++;
    }
    
    while (j < tn->n && tn->n != 1)
    {

        i = ft_add(str2, tn, &j);
        if (j < tn->n)
        {
            j--;
            str2[j] = i;
        }
    }
    if (tn->n == 1)
        i = str2[0];

    printf("Result = %d\n", i);

    return (0);
}
