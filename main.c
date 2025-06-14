# include "minishell.h" 

int    withspace(char *line)
{
    int    i;

    i = 0;
    while (line[i]) 
    {
        if (line[i] != '\n' && line[i] != ' ' && line[i] != '\t')
            return (0);
        i++;
    }
    return (1);
}

int    main(int argc, char **args, char **envp)
{
    char    *line;
    t_env_manager *env_mgr;

    (void)argc;
    env_mgr = create_env_manager();
    init_env_from_environ(env_mgr, envp);

    while (1) // shell loop
    {
        line = readline("minishell$ ");
        if (!line) // Ctrl+D pressed
        {
            write(1, "exit\n", 5);
            free_env_manager(env_mgr);
            exit(0);
        }
        if (line == NULL || withspace(line))
        {
            free(line);
            continue;
        }
        add_history(line);
        args = ft_split(line, ' ');
        handle_builtin(args, env_mgr); // pass env_mgr pointer here
        free_split(args);
        free(line);
    }
    free_env_manager(env_mgr);
    return 0;
}