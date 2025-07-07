# include "minishell.h"

int g_exit_status = 0;

int withspace(char *line)
{
	int i = 0;
	while (line[i])
	{
		if (!ft_isspace(line[i]))
			return 0;
		i++;
	}
	return 1;
}

void free_tokens(t_token *head)
{
	t_token *temp;

	while (head)
	{
		temp = head;
		head = head->next;
		free(temp->value);
		free(temp);
	}
}

t_env_manager *init_env_manager(char **envp)
{
	t_env_manager *mgr = create_env_manager();
	if (!mgr)
		return NULL;
	if (!init_env_from_environ(mgr, envp))
	{
		free(mgr);
		return NULL;
	}
	return mgr;
}

int main(int argc, char **argv, char **envp)
{
	char			*line;
	t_token			*tokens;
	t_pipeline		*pipeline;
	t_env_manager	*mgr;

	(void)argc;
	(void)argv;

	mgr = init_env_manager(envp);
	if (!mgr)
	{
		perror("minishell: environment initialization failed");
		exit(1);
	}

	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
		{
			write(1, "exit\n", 5);
			break;
		}
		if (*line == '\0' || withspace(line))
		{
			free(line);
			continue;
		}
		add_history(line);

		tokens = lexer(line);
		if (!tokens)
		{
			free(line);
			continue;
		}
		if (check_syntax_error(tokens))
		{
			free_tokens(tokens);
			write(2, "minishell: syntax error\n", 24);
			free(line);
			continue;
		}
		free_tokens(tokens);

		pipeline = parse_pipe_complete(line);
		if (!pipeline)
		{
			free(line);
			continue;
		}
		execute_pipeline(pipeline->commands, mgr);

		free_pipeline(pipeline);
		free(line);
	}

	free_env_manager(mgr);
	return g_exit_status;
}
