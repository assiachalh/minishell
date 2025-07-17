# include "minishell.h"

static char *_create_base_heredoc_path()
{
    char        *base_path;
    char        *pid_str;
    pid_t       pid;
    const char  *prefix = "/tmp/minishell_heredoc_";
    size_t      base_path_len;

    pid = getpid();
    pid_str = ft_itoa(pid);
    if (!pid_str)
    {
        perror("minishell: heredoc: ft_itoa failed");
        return NULL;
    }
    base_path_len = ft_strlen(prefix) + ft_strlen(pid_str) + 1;
    base_path = malloc(base_path_len);
    if (!base_path)
    {
        perror("minishell: heredoc: base path allocation failed");
        free(pid_str);
        return NULL;
    }
    ft_strcpy(base_path, prefix);
    ft_strcat(base_path, pid_str);
    free(pid_str);
    return base_path;
}

char *generate_unique_heredoc_filename()
{
    char        *base_path;
    char        *final_path;
    const char  *suffix = ".tmp";
    size_t      final_path_len;

    base_path = _create_base_heredoc_path();
    if (!base_path)
    {
        return NULL;
    }
    final_path_len = ft_strlen(base_path) + ft_strlen(suffix) + 1;
    final_path = malloc(final_path_len);
    if (!final_path)
    {
        perror("minishell: heredoc: final path allocation failed");
        free(base_path);
        return NULL;
    }
    ft_strcpy(final_path, base_path);
    ft_strcat(final_path, suffix);
    free(base_path);
    return final_path;
}

// --- Your handle_heredoc function ---
char *handle_heredoc(const char *delimiter)
{
    char    *line;
    char    *tmp_file_path;
    int     tmp_fd;
    
    tmp_file_path = generate_unique_heredoc_filename();
    if (!tmp_file_path)
    {
        return NULL; 
    }

    tmp_fd = open(tmp_file_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (tmp_fd == -1)
    {
        perror("minishell: heredoc: cannot open temporary file");
        free(tmp_file_path);
        return NULL;
    }

    while (1)
    {
        line = readline("> ");
        
        if (line == NULL)
        {
            break; 
        }

        if (ft_strcmp(line, delimiter) == 0)
        {
            free(line);
            break;
        }

        write(tmp_fd, line, ft_strlen(line));
        write(tmp_fd, "\n", 1);
        
        free(line);
    }
    
    close(tmp_fd);

    return tmp_file_path;
}

