# include "minishell.h"

// void execute_line(char *line, t_env_manager *mgr)
// {
//     t_token *tokens;
//     t_command *cmd_list;

//     tokens = lexer(line);
//     if (!tokens)
//         return;
//     cmd_list = parse_commands(tokens);
//     if (!cmd_list)
//     {
//         free_tokens(tokens);
//         return ;
//     }
//     execute_pipeline(cmd_list, mgr);
//     free_tokens(tokens);
//     free_commands(cmd_list);
// }

void execute_command(t_command *cmd, t_env_manager *mgr)
{
    char *path;

    if (!cmd || !cmd->args || !cmd->args[0])
        exit(0);

    path = get_path(cmd->args[0]);
    if (!path)
    {
        write(2, cmd->args[0], ft_strlen(cmd->args[0]));
        write(2, ": command not found\n", 20);
        exit(127);
    }

    execve(path, cmd->args, mgr->vars);  // Use mgr->vars here
    perror(cmd->args[0]);
    free(path);
    exit(126);
}

