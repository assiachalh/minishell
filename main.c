/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: narah <narah@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:24:16 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/07 23:08:48 by narah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status = 0;

void	execute_from_line(t_token *tokens, char *line, t_env_manager *mgr)
{
	t_pipeline	*pipeline;
	int			heredoc_total;

	free_tokens(tokens);
	pipeline = parse_pipe_complete(line, mgr);
	if (!pipeline)
		return (free(line));
	heredoc_total = count_total_heredocs(pipeline->commands);
	if (heredoc_total > 16)
	{
		write(2, "minishell: maximum here-document count exceeded\n", 48);
		g_exit_status = 2;
		free_pipeline(pipeline);
		return (free(line));
	}
	if (handle_heredocs(pipeline->commands) != 0)
		return (free_pipeline(pipeline), free(line));
	if (pipeline->commands && pipeline->commands->next)
		execute_pipeline(pipeline, mgr);
	else if (pipeline->commands)
		execute_command(pipeline->commands, mgr);
	cleanup_heredoc_files(16);
	free_pipeline(pipeline);
	free(line);
}

void	handle_syntax_error(t_token *tokens, char *line)
{
	free_tokens(tokens);
	write(2, "minishell: syntax error\n", 24);
	g_exit_status = 2;
	free(line);
}

void	exit_clean(t_env_manager *mgr)
{
	write(1, "exit\n", 5);
	free_env_manager(mgr);
	exit(g_exit_status);
}

void	main_loop(t_env_manager *mgr)
{
	char		*line;
	t_token		*tokens;

	while (1)
	{
		//setup_parent_signals();
		line = readline("minishell$ ");
		if (!line)
			exit_clean(mgr);
		if (line[0] == '\0' || withspace(line))
		{
			free(line);
			continue ;
		}
		add_history(line);
		tokens = lexer(line, mgr);
		if (tokens && check_syntax_error(tokens))
			handle_syntax_error(tokens, line);
		else
			execute_from_line(tokens, line, mgr);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_env_manager	*mgr;

	(void)argc;
	(void)argv;
	mgr = create_env_manager(envp);
	if (!mgr)
	{
		perror("minishell: failed to create env manager");
		return (1);
	}
	main_loop(mgr);
	return (0);
}
