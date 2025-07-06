#include "minishell.h"

void free_2d_array(char **arr)
{
    int i = 0;
    if (!arr)
        return;
    while (arr[i])
        free(arr[i++]);
    free(arr);
}

// convert t_token to char **
char **token_to_string_array(t_token *tokens)
{
    int count = 0;
    t_token *tmp = tokens;
    char **result;
    int i = 0;
    
    while (tmp)
    {
        count++;
        tmp = tmp->next;
    }
    result = malloc(sizeof(char *) * (count + 1));
    if (!result)
        return (NULL);
    tmp = tokens;
    while (i < count)
    {
        result[i] = ft_strdup(tmp->value);
        if (!result[i])
        {
            while (--i >= 0)
                free(result[i]);
            free(result);
            return (NULL);
        }
        tmp = tmp->next;
        i++;
    }
    result[i] = NULL;
    return (result);
}

// Parse single command from segment
t_command *parse_complete_cmd(char *segment)
{
    t_command *cmd;
    t_token *tokens;
    char **string_tokens;
    
    cmd = create_empty_cmd();
    if (!cmd)
        return (NULL);
    tokens = lexer(segment);
    if (!tokens)
    {
        free(cmd);
        return (NULL);
    }
    string_tokens = token_to_string_array(tokens);
    if (!string_tokens)
    {
        free_tokens(tokens);
        free(cmd);
        return (NULL);
    }
    handle_redirection(cmd, string_tokens);
    copy_args_skip_redir(cmd, string_tokens);
    parse_builtins(cmd);
    free_2d_array(string_tokens);
    free_tokens(tokens);
    return (cmd);
}
