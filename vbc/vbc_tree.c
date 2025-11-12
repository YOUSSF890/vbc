#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// #include <malloc.h>
// #include <stddef.h>

typedef struct node
{
    int val;
    struct node *l;
    struct node *r;
}   node;


void unexpected_char(char c)
{
    if (c)
        printf("Unexpexted token '%c'\n", c);
    else
        printf("Unexpexted end of input \n");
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
    n = strlen(str);
    if (str[0] != '(' && !isdigit(str[0]))
        return (unexpected_char(str[0]),1);
    while (str[i])
    {
        if (!ft_pf(str[i]) && !isdigit(str[i]) && str[i] != '(' && str[i] != ')')
            return (unexpected_char(str[i]),1);
        else if (i + 1 < n && ft_pf(str[i]) && f(t_pf(str[i + 1]) || str[i + 1] == ')'))
            return (unexpected_char(str[i + 1]),1);
        // else if (i + 1 < n && ft_pf(str[i]) &&  str[i + 1] == ')')
        //     return (unexpected_char(str[i + 1]),1);
        else if (i + 1 < n && str[i] == '(' && ft_pf(str[i + 1]))
            return (unexpected_char(str[i + 1]),1);
        else if (i + 1 < n && ((str[i] == ')' && str[i + 1] == '(')
            || (str[i] == '(' && str[i + 1] == ')')))
            return (unexpected_char(str[i + 1]),1);
        else if (i + 1 < n && isdigit(str[i]) && (isdigit(str[i + 1]) || str[i + 1] == '('))
            return (unexpected_char(str[i + 1]),1);
        else if (str[i] == '(')
            m++;
        else if (str[i] == ')')
            m--;
        i++;
    }
    if (ft_pf(str[n - 1]))
        return (unexpected_char('\0'),1);
    if(m > 0)
        return (unexpected_char('('),1);
    else if (m < 0)
        return (unexpected_char(')'),1);
    return (0);
}

node * new_node()
{
    node *ret = calloc(1, sizeof(node));
    if (!ret)
        return (NULL);
    ret->l = NULL;
    ret->r = NULL;
    return (ret);
}

void destroy_tree(node *n)
{
    if (!n)
        return ;
    if (n->r != NULL)
        destroy_tree(n->r);
    else if (n->l != NULL)
        destroy_tree(n->l);
    free(n);
}

node *eval_tree(node* root)
{
    int a;

    if (root == NULL)
        return (0);
    if (root->r != NULL)
    {
        root->r->val = root->r->val * root->val;
        root = eval_tree(root->r);
    }
    else if (root->l != NULL)
    {
        if (root->l->r == NULL)
        {
            root->l->val = root->l->val + root->val;
            root = eval_tree(root->l);
        }
        else if (root->l->r != NULL)
        {
            a = root->val;
            root = eval_tree(root->l);
            root->val = a + root->val;
        }
    }
    return (root);
}

int parse_expr(char *s, int *i)
{
    node *root = new_node();
    node *tree = root;
    int t = 0;
    while (1)
    {
        if (isdigit(s[*i]) && s[*i + 1] == '+')
        {
            root->val = atoi(&s[*i]);
            root->l = new_node();
            root = root->l;
            *i += 2;
        }
        else if (isdigit(s[*i]) && s[*i + 1] == '*')
        {
            root->val = atoi(&s[*i]);
            root->r = new_node();
            root = root->r;
            *i += 2;
        }
        else if (s[*i] == '(')
        {
            (*i)++;
            root->val = parse_expr(s, i);
            if (s[*i] == '*')
            {
                root->r = new_node();
                root = root->r;
                (*i)++;
            }
            else if (s[*i] == '+')
            {
                root->l = new_node();
                root = root->l;
                (*i)++;
            }
        }
        else if ((isdigit(s[*i]) && s[*i + 1] == '\0') || s[*i] == '\0')
        {
            if (isdigit(s[*i]) && s[*i + 1] == '\0')
                root->val = atoi(&s[(*i)++]);
            tree = eval_tree(tree);
            t = tree->val;
            break ;
        }
        else if ((isdigit(s[*i]) && s[*i + 1] == ')') || s[*i] == ')')
        {
            if (isdigit(s[*i]) && s[*i + 1] == ')')
                root->val = atoi(&s[(*i)++]);
            tree = eval_tree(tree);
            t = tree->val;
            (*i)++;
            break ;
        }
    }
    destroy_tree(tree);
    return (t);
}


int main (int argc, char** argv)
{
    int t;
    int i;

    i = 0;
    if (argc!= 2)
        return 1;
    
    if (prasin(argv[1]))
        return (1);
    t = parse_expr(argv[1], &i);
    printf("%d\n", t);
    return (0);
}