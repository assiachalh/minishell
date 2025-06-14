# include "minishell.h"

static int print_export_error(char *key)
{
	write(2, "minishell: export: `", 21);
	write(2, key, strlen(key));
	write(2, "': not a valid identifier\n", 27);
	return (1);
}

int export_with_value(char *arg, t_env_manager *mgr)
{
	char	*equal;
	char	*key;
	char	*value;
	char	*full;

	equal = strchr(arg, '=');
	*equal = '\0';
	key = arg;
	value = equal + 1;
	if (!is_valid_identifier(key))
		return (*equal = '=', print_export_error(key));
	full = malloc(strlen(key) + strlen(value) + 2);
	if (!full)
		return (*equal = '=', write(2, "minishell: export: malloc failed\n", 33), 1);
	strcpy(full, key);
	strcat(full, "=");
	strcat(full, value);
	*equal = '=';
	if (!add_or_update_var(mgr, full))
		return (free(full), 1);
	return (0);
}

int export_only_key(char *arg, t_env_manager *mgr)
{
    if (!is_valid_identifier(arg))
    {
        write(2, "minishell: export: `", 21);
        write(2, arg, strlen(arg));
        write(2, "': not a valid identifier\n", 27);
        return (1);
    }
    char *copy = strdup(arg);
    if (!copy || !add_or_update_var(mgr, copy))
    {
        free(copy);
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
        return (0);
    }
    while (args[i])
    {
        if (strchr(args[i], '='))
            export_with_value(args[i], mgr);
        else
            export_only_key(args[i], mgr);
        i++;
    }
    return (0);
}
