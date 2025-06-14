# include "minishell.h"

void builtin_pwd(void)
{
    char *cwd;
    cwd = getcwd(NULL, 0);
    if (!cwd)
    {
        perror("pwd");
        return ;
    }
    write (1, cwd, ft_strlen(cwd));
    write(1, "\n", 1);
    free(cwd);
}