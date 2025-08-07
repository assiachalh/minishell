/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:20:21 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:20:23 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_segments(char **segments, int count)
{
	int	i;

	i = 0;
	while (i < count)
		free(segments[i++]);
	free(segments);
}

static char	**split_input_into_segments(char *input, int *pipe_count)
{
	char	**segments;

	if (!input || !*input)
		return (NULL);
	segments = ft_split_pipes(input, pipe_count);
	return (segments);
}

static t_pipeline	*parse_pipe_segments(char **segments, int pipe_count,
		t_env_manager *mgr)
{
	t_pipeline	*pipe;
	t_command	*cmd;
	int			i;

	(void)pipe_count;
	i = 0;
	pipe = create_pipe();
	if (!pipe)
		return (NULL);
	while (segments[i])
	{
		cmd = parse_complete_cmd(segments[i], mgr);
		if (!cmd)
			return (free_pipeline(pipe), NULL);
		add_cmd_to_pipe(pipe, cmd);
		i++;
	}
	if (pipe->cmd_count == 0)
	{
		free_pipeline(pipe);
		return (NULL);
	}
	return (pipe);
}

t_pipeline	*parse_pipe_complete(char *input, t_env_manager *mgr)
{
	t_pipeline	*pipe;
	char		**segments;
	int			pipe_count;

	segments = split_input_into_segments(input, &pipe_count);
	if (!segments)
		return (NULL);
	pipe = parse_pipe_segments(segments, pipe_count, mgr);
	free_segments(segments, pipe_count);
	return (pipe);
}
