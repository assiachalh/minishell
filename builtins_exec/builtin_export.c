# include "minishell.h"

static int print_export_error(char *key)
{
	write(2, "minishell: export: `", 21);
	write(2, key, ft_strlen(key));
	write(2, "': not a valid identifier\n", 27);
    g_exit_status = 1;
	return (1);
}

int export_with_value(char *arg, t_env_manager *mgr)
{
	char	*equal;
	char	*key;
	char	*value;
	char	*full;

	equal = ft_strchr(arg, '=');
	*equal = '\0';
	key = arg;
	value = equal + 1;
	if (!is_valid_identifier(key))
		return (*equal = '=', print_export_error(key));
	full = malloc(strlen(key) + ft_strlen(value) + 2);
	if (!full)
    {
        g_exit_status = 0;
		return (0);
    }
	ft_strcpy(full, key);
	ft_strcat(full, "=");
	ft_strcat(full, value);
	*equal = '=';
	if (!add_or_update_var(mgr, full))
		return (free(full), 1);
    g_exit_status = 0;
	return (0);
}

int export_only_key(char *arg, t_env_manager *mgr)
{
    if (!is_valid_identifier(arg))
    {
        write(2, "minishell: export: `", 21);
        write(2, arg, ft_strlen(arg));
        write(2, "': not a valid identifier\n", 27);
        g_exit_status = 1;
        return (1);
    }
    char *copy = ft_strdup(arg);
    if (!copy || !add_or_update_var(mgr, copy))
    {
        free(copy);
        g_exit_status = 1;
        return (1);
    }
    return (0);
}

int builtin_export(char **args, t_env_manager *mgr)
{
    int i;

    i = 1;
    if (!args[1])
    {
        print_export_list(mgr);
        g_exit_status = 0;
        return (0);
    }
    while (args[i])
    {
        if (ft_strchr(args[i], '='))
            export_with_value(args[i], mgr);
        else
            export_only_key(args[i], mgr);
        i++;
    }
    g_exit_status = 0;
    return (0);
}
