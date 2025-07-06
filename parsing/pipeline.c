#include "minishell.h"

t_pipeline *create_pipe(void)
{
    t_pipeline *pipe = malloc(sizeof(t_pipeline));
    if (!pipe)
        return (NULL);
    pipe->commands = NULL;
    pipe->cmd_count = 0;
    return (pipe);
}

void free_cmd(t_command *cmd)
{
    int i;

    if (!cmd)
        return;
    if (cmd->args)
    {
        for (i = 0; cmd->args[i]; i++)
            free(cmd->args[i]);
        free(cmd->args);
    }
    free(cmd->input_file);
    free(cmd->output_file);
    free(cmd->heredoc_delim);
    free(cmd);
}

void free_pipeline(t_pipeline *pipe)
{
    t_command *tmp;
    t_command *next;

    if (!pipe)
        return;
    tmp = pipe->commands;
    while (tmp)
    {
        next = tmp->next;
        free_cmd(tmp);
        tmp = next;
    }
    free(pipe);
}

void add_cmd_to_pipe(t_pipeline *pipe, t_command *cmd)
{
    t_command *current;

    if (!pipe || !cmd)
        return;
    if (!pipe->commands)
        pipe->commands = cmd;
    else
    {
        current = pipe->commands;
        while (current->next)
            current = current->next;
        current->next = cmd;
    }
    pipe->cmd_count++;
}

static int count_pipes(char *input)
{
    int count = 1;
    int i = 0;

    while (input[i])
    {
        if (input[i] == '|')
            count++;
        i++;
    }
    return (count);
}

static void free_segments(char **segments, int count)
{
    int i = 0;
    while (i < count)
        free(segments[i++]);
    free(segments);
}

static char **split_pipes_loop(char *input, char **segments)
{
    int i = 0, start = 0, seg_index = 0;

    while (input[i])
    {
        if (input[i] == '|')
        {
            segments[seg_index] = ft_substr(input, start, i - start);
            if (!segments[seg_index])
            {
                free_segments(segments, seg_index);
                return (NULL);
            }
            seg_index++;
            i++;
            while (input[i] == ' ')
                i++;
            start = i;
        }
        else
            i++;
    }
    if (start < i)
    {
        segments[seg_index] = ft_substr(input, start, i - start);
        if (!segments[seg_index])
        {
            free_segments(segments, seg_index);
            return (NULL);
        }
        seg_index++;
    }
    segments[seg_index] = NULL;
    return segments;
}

char **ft_split_pipes(char *input, int *pipe_count)
{
    char **segments;

    if (!input)
        return (NULL);
    *pipe_count = count_pipes(input);
    segments = malloc(sizeof(char *) * (*pipe_count + 1));
    if (!segments)
        return (NULL);
    return split_pipes_loop(input, segments);
}

t_pipeline *parse_pipe_complete(char *input)
{
    t_pipeline *pipe;
    char **segments;
    int pipe_count, i = 0;
    t_command *cmd;

    if (!input || !*input)
        return (NULL);
    segments = ft_split_pipes(input, &pipe_count);
    if (!segments)
        return (NULL);
    pipe = create_pipe();
    if (!pipe)
    {
        free_segments(segments, pipe_count);
        return (NULL);
    }
    while (segments[i])
    {
        cmd = parse_complete_cmd(segments[i]);
        if (!cmd)
        {
            free_segments(segments, pipe_count);
            free_pipeline(pipe);
            return (NULL);
        }
        add_cmd_to_pipe(pipe, cmd);
        free(segments[i]);
        i++;
    }
    free(segments);
    if (pipe->cmd_count == 0)
    {
        free_pipeline(pipe);
        return (NULL);
    }
    return pipe;
}
//correct