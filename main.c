/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: narah <narah@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:24:16 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/04 15:53:22 by narah            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

int main(int argc, char **argv, char **envp)
{
    char *line;
    t_pipeline *pipeline;
    t_token *tokens;
    t_env_manager *mgr;
    int heredoc_total;

    (void)argc;
    (void)argv;
    mgr = create_env_manager(envp);
    if (!mgr)
    {
        perror("minishell: failed to create env manager");
        return 1;
    }
    set_env_manager(mgr);
    while (1)
    {
        setup_parent_signals();
        line = readline("minishell$ ");
        if (!line)
        {
            write(1, "exit\n", 5);
            free_env_manager(mgr);
            exit(g_exit_status);
        }
        if (*line == '\0' || withspace(line))
        {
            free(line);
            continue;
        }
        add_history(line);
        tokens = lexer(line);
        if (tokens && check_syntax_error(tokens))
        {
            free_tokens(tokens);
            write(2, "minishell: syntax error\n", 24);
            g_exit_status = 2;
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
        heredoc_total = count_total_heredocs(pipeline->commands);
        if (heredoc_total > 16)
        {
	        write(2, "minishell: maximum here-document count exceeded\n", 48);
	        g_exit_status = 2;
	        free_pipeline(pipeline);
	        free(line);
	        continue;
        }
        if (handle_heredocs(pipeline->commands) != 0)
        {
	        free_pipeline(pipeline);
	        free(line);
	        continue;
        }
        if (pipeline->commands && pipeline->commands->next)
            execute_pipeline(pipeline, mgr);
        else if (pipeline->commands)
            execute_command(pipeline->commands, mgr);
        cleanup_heredoc_files(16);
        free_pipeline(pipeline);
        free(line);
    }
    return 0;
}
