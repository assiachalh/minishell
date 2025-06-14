# include "minishell.h"

int add_var(t_env_manager *mgr, char *var)
{
    char **new_vars;
    int j;

    new_vars = malloc(sizeof(char *) * (mgr->count + 2));
    if (!new_vars)
        return (0);
    j = 0;
    while (j < mgr->count)
    {
        new_vars[j] = mgr->vars[j];
        j++;
    }
    new_vars[j] = ft_strdup(var);
    if (!new_vars[j])
    {
        free(new_vars);
        return 0;
    }
    new_vars[j + 1] = NULL;
    free(mgr->vars);
    mgr->vars = new_vars;
    mgr->count++;
    return (1);
}

int is_valid_identifier(const char *str)
{
    int i;
    int j;

    i = 0;
    while (str[i] && str[i] != '=')
        i++;
    if (i == 0)
        return 0;
    if (!((str[0] >= 'A' && str[0] <= 'Z') ||
          (str[0] >= 'a' && str[0] <= 'z') ||
           str[0] == '_'))
        return 0;
    j = 1;
    while (j < i)
    {
        if (!((str[j] >= 'A' && str[j] <= 'Z') ||
              (str[j] >= 'a' && str[j] <= 'z') ||
              (str[j] >= '0' && str[j] <= '9') ||
               str[j] == '_'))
            return 0;
        j++;
    }
    return (1);
}
