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
        g_exit_status = 1;
        return (0);
    }
    new_vars[j + 1] = NULL;
    free(mgr->vars);
    mgr->vars = new_vars;
    mgr->count++;
    g_exit_status = 0;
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
        return (0);
    if (!((str[0] >= 'A' && str[0] <= 'Z') || (str[0] >= 'a' && str[0] <= 'z') || str[0] == '_'))
    {
        g_exit_status = 1;
        return (0);
    }
    j = 1;
    while (j < i)
    {
        if (!((str[j] >= 'A' && str[j] <= 'Z') || (str[j] >= 'a' && str[j] <= 'z') ||
              (str[j] >= '0' && str[j] <= '9') || str[j] == '_'))
        {
            g_exit_status = 1;
            return (0);
        }
        j++;
    }
    return (1);
}

char *get_env(const char *name)
{
    char *value;

    if (!name || *name == '\0' || strchr(name, '='))
        return (NULL);
    value = getenv(name);
    if (!value)
        return (NULL);
    return (strdup(value));
}

t_env_manager *create_env_manager(void)
{
    t_env_manager *mgr;

    mgr = malloc(sizeof(t_env_manager));
    if (!mgr)
        return (NULL);
    mgr->count = 0;
    mgr->vars = NULL;
    return (mgr);
}
