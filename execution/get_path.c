# include "minishell.h"

void ft_putstr_fd(const char *s, int fd)
{
    if (!s)
        return ;
    write(fd, s, ft_strlen(s));
}

char	*join_path(char *dir, char *cmd)
{
	char	*temp;
	char	*full_path;

	temp = ft_strjoin(dir, "/");
	if (!temp)
		return (NULL);
	full_path = ft_strjoin(temp, cmd);
	free(temp);
	return (full_path);
}

char	*search_in_paths(char **paths, char *cmd)
{
	int		i;
	char	*full;

	i = 0;
	while (paths[i])
	{
		full = join_path(paths[i], cmd);
		if (full && access(full, X_OK) == 0)
		{
			free_split(paths);
			return (full);
		}
		free(full);
		i++;
	}
	free_split(paths);
	return (NULL);
}

char *get_path(char *cmd, t_env_manager *mgr)
{
    char *path_env;
    char **paths;

    if (!cmd)
        return NULL;
    if (ft_strchr(cmd, '/'))
        return (ft_strdup(cmd));
    path_env = get_env("PATH", mgr);
    if (!path_env)
        return (NULL);
    paths = ft_split(path_env, ':');
    if (!paths)
        return (NULL);
    return (search_in_paths(paths, cmd));
}
