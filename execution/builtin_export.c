#include "minishell.h"

int print_export_error(char *key)
{
    write(2, "minishell: export: `", 21);
    write(2, key, ft_strlen(key));
    write(2, "': not a valid identifier\n", 27);
    g_exit_status = 1;
    return (1);
}

int split_key_value(char *arg, char **key, char **value)
{
    char *equal = ft_strchr(arg, '=');
    if (!equal)
        return (0);
    if (equal != arg && *(equal - 1) == '+')
    {
        print_export_error("+=");
        return (-1);
    }
    *equal = '\0';
    *key = arg;
    *value = equal + 1;
    if (!is_valid_identifier(*key))
    {
        *equal = '=';
        print_export_error(*key);
        return (-1);
    }
    return (1);
}

int export_with_value(char *arg, t_env_manager *mgr)
{
    char *key = NULL;
    char *value = NULL;
    char *full;

    int ret = split_key_value(arg, &key, &value);
    if (ret <= 0)
        return (1);
    full = malloc(ft_strlen(key) + ft_strlen(value) + 2);
    if (!full)
    {
        g_exit_status = 1;
        return (1);
    }
    ft_strcpy(full, key);
    ft_strcat(full, "=");
    ft_strcat(full, value);

    if (!add_or_update_var(mgr, full))
    {
        free(full);
        return (1);
    }
    free(full);
    g_exit_status = 0;
    return (0);
}

int export_only_key(char *arg, t_env_manager *mgr)
{
    if (!is_valid_identifier(arg))
        return print_export_error(arg);
    char *copy = ft_strdup(arg);
    if (!copy)
    {
        g_exit_status = 1;
        return (1);
    }
    if (!add_or_update_var(mgr, copy))
    {
        free(copy);
        g_exit_status = 1;
        return (1);
    }
    free(copy);
    g_exit_status = 0;
    return (0);
}

int builtin_export(t_command *cmd, t_env_manager *mgr)
{
    int i;

    if (!cmd->args[1])
    {
        print_export_list(mgr);
        g_exit_status = 0;
        return (0);
    }
    i = 1;
    while (cmd->args[i])
    {
        if (ft_strchr(cmd->args[i], '='))
            export_with_value(cmd->args[i], mgr);
        else
            export_only_key(cmd->args[i], mgr);
        i++;
    }
    g_exit_status = 0;
    return (0);
}
