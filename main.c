/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <aschalh@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 20:24:16 by aschalh           #+#    #+#             */
/*   Updated: 2025/06/13 11:44:55 by aschalh          ###   ########.fr       */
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

int main(void)
{
    char *line;
    t_pipeline *pipeline;
    t_token *tokens;

    while (1)
    {
        line = readline("minishell$ ");
        if (!line)
        {
            write(1, "exit\n", 5);
            exit(0);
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
        debugger(pipeline->commands);
        /*t_command *current = pipeline->commands;
        while (current)
        {
            debugger(current);
            current = current->next;
        }*/
        free_pipeline(pipeline);
        free(line);
    }
}
