# include "minishell.h"

int has_equal_sign(const char *s)
{
    if (ft_strchr(s, '=') != NULL)
        return (1);
    return (0);
}

int _update_var_string(t_env_manager *mgr, int index, char *new_var_string)
{
    char *copy = ft_strdup(new_var_string);
    if (!copy)
    {
        g_exit_status = 1;
        return (0);
    }
    free(mgr->vars[index]);
    mgr->vars[index] = copy;
    return (1);
}

int update_var_if_exists(t_env_manager *mgr, char *var, size_t key_len)
{
    int i = 0;
    int var_has_value_in_input;

    i = 0;
    var_has_value_in_input = has_equal_sign(var);
    while (i < mgr->count)
    {
        if (ft_strncmp(mgr->vars[i], var, key_len) == 0 &&
            (mgr->vars[i][key_len] == '=' || mgr->vars[i][key_len] == '\0'))
        {
            if (var_has_value_in_input) 
            {
                if (!_update_var_string(mgr, i, var))
                    return (0);
            }
            return (1); 
        }
        i++;
    }
    return (-1);
}
