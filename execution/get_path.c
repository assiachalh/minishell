# include "minishell.h"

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

char	*get_path(char *cmd)
{
	char	*path_env;
	char	**paths;

	if (!cmd || ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path_env = getenv("PATH");
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	return (search_in_paths(paths, cmd));
}
int main(int argc, char **argv)
{
	char *resolved_path;

	if (argc != 2)
	{
		printf("Usage: %s <command>\n", argv[0]);
		return (1);
	}
	resolved_path = get_path(argv[1]);
	if (resolved_path)
	{
		printf("Resolved path: %s\n", resolved_path);
		free(resolved_path);
	}
	else
		printf("Command not found in PATH.\n");
	return (0);
}


