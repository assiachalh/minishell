# include "minishell.h"

void cd(char **args, char **envp)
{
    char *path;

    (void)envp;

    if (!args[1])
    {
        path = getenv("HOME");
        if (!path)
        {
            write (2, "cd : HOME not set\n", 18);
            return ;
        }
    }
    else
        path = args[1];
    if (chdir(path) != 0)
    {
        write(2, "cd: ", 4);
        write(2, path, strlen(path));
        write(2, ": ", 2);
        write(2, strerror(errno), strlen(strerror(errno)));
        write(2, "\n", 1);
    }
}