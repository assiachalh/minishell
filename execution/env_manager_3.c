# include "minishell.h"

char **create_new_vars_array(t_env_manager *mgr, char *var)
{
    char **new_vars = malloc(sizeof(char *) * (mgr->count + 2));
    if (!new_vars)
        return (NULL);

    int i = 0;
    while (i < mgr->count)
    {
        new_vars[i] = mgr->vars[i];
        i++;
    }

    new_vars[i] = ft_strdup(var);
    if (!new_vars[i])
    {
        free(new_vars);
        g_exit_status = 1;
        return (NULL);
    }

    new_vars[i + 1] = NULL;
    return new_vars;
}

int add_var(t_env_manager *mgr, char *var)
{
    char **new_vars = create_new_vars_array(mgr, var);
    if (!new_vars)
        return (0);

    free(mgr->vars);
    mgr->vars = new_vars;
    mgr->count++;
    bubble_sort(mgr->vars, mgr->count);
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

t_env_manager *create_env_manager(char **envp)
{
    t_env_manager *mgr;

    mgr = malloc(sizeof(t_env_manager));
    if (!mgr)
        return (NULL);
    mgr->count = 0;
    mgr->vars = NULL;
    if (!init_env_from_environ(mgr, envp))
    {
        free(mgr);
        return (NULL);
    }
    return (mgr);
}

char *get_env_value(t_env_manager *mgr, const char *key)
{
    int i = 0;
    size_t key_len = ft_strlen(key);
    
    while (mgr->vars[i])
    {
        if (ft_strncmp(mgr->vars[i], key, key_len) == 0 && mgr->vars[i][key_len] == '=')
        {
            return mgr->vars[i] + key_len + 1;
        }
        i++;
    }
    return NULL;
}
