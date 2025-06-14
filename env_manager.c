# include "minishell.h"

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

static int count_env(char **envp)
{
    int i;

    i = 0;
    while (envp[i])
        i++;
    return (i);
}

int init_env_from_environ(t_env_manager *mgr, char **envp)
{
    int size;
    int i;

    size = count_env(envp);
    i = 0;
    mgr->vars = malloc(sizeof(char *) * (size + 1));
    if (!mgr->vars)
        return (0);
    while (i < size)
    {
        mgr->vars[i] = ft_strdup(envp[i]);
        if (!mgr->vars[i])
        {
            free_partial_vars(mgr->vars, i);
            mgr->vars = NULL;
            return 0;
        }
        i++;
    }
    mgr->vars[size] = NULL;
    mgr->count = size;
    return (1);
}

static int update_var_if_exists(t_env_manager *mgr, char *var, size_t key_len)
{
    int i;

    i = 0;
    while (i < mgr->count)
    {
        if (ft_strncmp(mgr->vars[i], var, key_len) == 0 &&
            (mgr->vars[i][key_len] == '=' || mgr->vars[i][key_len] == '\0'))
        {
            free(mgr->vars[i]);
            mgr->vars[i] = ft_strdup(var);
            if (!mgr->vars[i])
                return 0;
            return 1;
        }
        i++;
    }
    return (-1);
}

int add_or_update_var(t_env_manager *mgr, char *var)
{
    size_t key_len;
    int res;

    key_len = 0;
    while (var[key_len] && var[key_len] != '=')
        key_len++;
    res = update_var_if_exists(mgr, var, key_len);
    if (res != -1)
        return res;
    return (add_var(mgr, var));
}
