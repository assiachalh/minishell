#include "minishell.h"

void debugger(t_command *pipeline)
{
    t_command *cmd = pipeline;
    int idx = 1;
    char *redir_types[] = {"Input", "Output", "Append", "Heredoc"};

    while (cmd)
    {
        printf("######## Command %d ########\n", idx++);
        if (cmd->args)
        {
            int i = 0;
            while (cmd->args[i])
            {
                printf("Arg %d --> %s\n", i + 1, cmd->args[i]);
                i++;
            }
        }
        else
        {
            printf("No args\n");
        }

        t_redirection *redir = cmd->redirections;
        while (redir)
        {
            printf("%s Redirection: %s\n", redir_types[redir->type], redir->filename);
            if (redir->type == REDIR_APPEND)
                printf("Append Mode        : yes\n");
            else if (redir->type == REDIR_OUTPUT)
                printf("Append Mode        : no\n");
            redir = redir->next;
        }
        cmd = cmd->next;
    }
}
