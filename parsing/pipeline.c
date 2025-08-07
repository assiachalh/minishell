/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aschalh <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 20:20:29 by aschalh           #+#    #+#             */
/*   Updated: 2025/08/06 20:20:31 by aschalh          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_and_handle_quotes(t_parse_state *state, char c,
		int first_call)
{
	if (first_call)
	{
		state->i = 0;
		state->start = 0;
		state->seg_index = 0;
		state->quote = 0;
	}
	if (!state->quote && (c == '"' || c == '\''))
		state->quote = c;
	else if (state->quote && c == state->quote)
		state->quote = 0;
}

static int	add_segment_and_update(const char *input, char **segments,
		t_parse_state *state)
{
	segments[state->seg_index] = ft_substr(input, state->start, state->i
			- state->start);
	if (!segments[state->seg_index])
	{
		free_segments(segments, state->seg_index);
		return (0);
	}
	state->seg_index++;
	state->i++;
	while (input[state->i] && input[state->i] == ' ')
		state->i++;
	state->start = state->i;
	state->i--;
	return (1);
}

static int	add_final_segment(const char *input, char **segments,
		t_parse_state *state, int max_segments)
{
	if (state->start < state->i && state->seg_index < max_segments - 1)
	{
		segments[state->seg_index] = ft_substr(input, state->start, state->i
				- state->start);
		if (!segments[state->seg_index])
		{
			free_segments(segments, state->seg_index);
			return (0);
		}
		state->seg_index++;
	}
	return (1);
}

static char	**split_pipes_loop(const char *input, char **segments,
		int max_segments)
{
	t_parse_state	state;

	init_and_handle_quotes(&state, 0, 1);
	if (!input || ft_strisspace(input))
		return (NULL);
	while (input[state.i] && state.seg_index < max_segments - 1)
	{
		init_and_handle_quotes(&state, input[state.i], 0);
		if (!state.quote && input[state.i] == '|')
		{
			if (!add_segment_and_update(input, segments, &state))
				return (NULL);
		}
		state.i++;
	}
	if (!add_final_segment(input, segments, &state, max_segments))
		return (NULL);
	segments[state.seg_index] = NULL;
	return (segments);
}

char	**ft_split_pipes(char *input, int *pipe_count)
{
	char	**segments;

	if (!input)
		return (NULL);
	*pipe_count = count_pipes(input);
	segments = malloc(sizeof(char *) * (*pipe_count + 1));
	if (!segments)
		return (NULL);
	return (split_pipes_loop(input, segments, *pipe_count + 1));
}
