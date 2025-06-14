# include "minishell.h"

void free_split(char **split)
{
    int i;

    i = 0;
    if (!split)
        return ;
    while (split[i])
    {
        free(split[i]);
        i++;
    }
    free(split);
}

void free_env_manager(t_env_manager *mgr)
{
    int i;

    i = 0;
    while (i < mgr->count)
    {
        free(mgr->vars[i]);
        i++;
    }
    free(mgr->vars);
    free(mgr);
}
void free_partial_vars(char **vars, int count)
{
    int i;

    i = 0;
    while (i < count)
    {
        free(vars[i]);
        i++;
    }
    free(vars);
}