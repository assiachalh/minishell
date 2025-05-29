# include "minishell.h"

int main (int argc, char **argv, char **envp)
{
    if (argc > 1 && strcmp(argv[1] , "cd") == 0)
        cd(&argv[1], envp);
    else
        write(1, "Usage: ./minishell cd [path]\n", 30);
    return (0);
}