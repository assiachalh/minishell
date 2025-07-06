#include "minishell.h"
#include <stdio.h>

void print_args(t_command *cmd)
{
    int i = 0;

    if (!cmd)
        return;

    printf("******* ARGS **********\n");

    if (cmd->args)
    {
        while (cmd->args[i])
        {
            printf("Arg %d --> %s\n", i + 1, cmd->args[i]);
            i++;
        }
    }
    else
        printf("No args\n");

    if (cmd->input_file)
        printf("Input Redirection  : %s\n", cmd->input_file);
    if (cmd->output_file)
        printf("Output Redirection : %s\n", cmd->output_file);
    if (cmd->heredoc_delim)
        printf("Heredoc Delimiter  : %s\n", cmd->heredoc_delim);

    if (cmd->output_file)
        printf("Append Mode        : %s\n", cmd->append_mode ? "yes" : "no");

    printf("***********************\n");
}
