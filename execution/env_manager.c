# include "minishell.h"

int copy_env_vars(t_env_manager *mgr, char **envp, int size)
{
	int i;

	i = 0;
	while (i < size)
	{
		mgr->vars[i] = ft_strdup(envp[i]);
		if (!mgr->vars[i])
		{
			free_partial_vars(mgr->vars, i);
			mgr->vars = NULL;
			mgr->count = 0;
			g_exit_status = 1;
			return (0);
		}
		i++;
	}
	mgr->vars[i] = NULL;
	return (1);
}
int init_env_from_environ(t_env_manager *mgr, char **envp)
{
	int size;

	size = 0;
	while (envp[size])
		size++;
	mgr->vars = malloc(sizeof(char *) * (size + 1));
	if (!mgr->vars)
		return (0);
	if (!copy_env_vars(mgr, envp, size))
		return (0);
	mgr->count = size;
	return (1);
}

int update_var_if_exists(t_env_manager *mgr, char *var, size_t key_len)
{
	int i;

    i = 0;
	while (i < mgr->count)
	{
		if (ft_strncmp(mgr->vars[i], var, key_len) == 0 &&
			(mgr->vars[i][key_len] == '=' || mgr->vars[i][key_len] == '\0'))
		{
			char *copy = ft_strdup(var);
			if (!copy)
				return (g_exit_status = 1, 0);
			free(mgr->vars[i]);
			mgr->vars[i] = copy;
			return (1);
		}
		i++;
	}
	return (-1);
}

int add_or_update_var(t_env_manager *mgr, char *var)
{
    size_t key_len;
    int result;

    key_len = 0;
    while (var[key_len] && var[key_len] != '=')
        key_len++;
    result = update_var_if_exists(mgr, var, key_len);
    if (result == -1) 
        result = add_var(mgr, var);
    else if (result == 1) 
        bubble_sort(mgr->vars, mgr->count);
    return result;
}

char *make_full_var(char *key, char *value)
{
	char *full;
	full = malloc(ft_strlen(key) + ft_strlen(value) + 2);
	if (!full)
		return (NULL);
	ft_strcpy(full, key);
	ft_strcat(full, "=");
	ft_strcat(full, value);
	return (full);
}
