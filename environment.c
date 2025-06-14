# include "minishell.h"

static int count_env(char **envp)
{
    int i;

    i = 0;
    while (envp[i])
        i++;
    return i;
}

t_env_manager *create_env_manager(void)
{
    t_env_manager *mgr;

    mgr = malloc(sizeof(t_env_manager));
    if (!mgr)
        return NULL;
    mgr->count = 0;
    mgr->vars = NULL;
    return mgr;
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

#include <stdlib.h>

static void free_partial_vars(char **vars, int count)
{
    int i = 0;
    while (i < count)
    {
        free(vars[i]);
        i++;
    }
    free(vars);
}

int init_env_from_environ(t_env_manager *mgr, char **envp)
{
    int size = count_env(envp);
    int i = 0;

    mgr->vars = malloc(sizeof(char *) * (size + 1));
    if (!mgr->vars)
        return 0;

    while (i < size)
    {
        mgr->vars[i] = strdup(envp[i]);
        if (!mgr->vars[i])
        {
            free_partial_vars(mgr->vars, i);
            mgr->vars = NULL;
            return 0;
        }
        i++;
    }
    mgr->vars[size] = NULL;
    mgr->count = size;
    return 1;
}

static int update_var_if_exists(t_env_manager *mgr, char *var, size_t key_len)
{
    int i = 0;
    while (i < mgr->count)
    {
        if (strncmp(mgr->vars[i], var, key_len) == 0 &&
            (mgr->vars[i][key_len] == '=' || mgr->vars[i][key_len] == '\0'))
        {
            free(mgr->vars[i]);
            mgr->vars[i] = strdup(var);
            if (!mgr->vars[i])
                return 0;
            return 1;
        }
        i++;
    }
    return -1; // not found
}

static int add_var(t_env_manager *mgr, char *var)
{
    char **new_vars;
    int j;

    new_vars = malloc(sizeof(char *) * (mgr->count + 2));
    if (!new_vars)
        return 0;
    j = 0;
    while (j < mgr->count)
    {
        new_vars[j] = mgr->vars[j];
        j++;
    }
    new_vars[j] = strdup(var);
    if (!new_vars[j])
    {
        free(new_vars);
        return 0;
    }
    new_vars[j + 1] = NULL;
    free(mgr->vars);
    mgr->vars = new_vars;
    mgr->count++;
    return 1;
}

int add_or_update_var(t_env_manager *mgr, char *var)
{
    size_t key_len;
    int res;

    key_len = 0;
    while (var[key_len] && var[key_len] != '=')
        key_len++;

    res = update_var_if_exists(mgr, var, key_len);
    if (res != -1)
        return res;
    return add_var(mgr, var);
}

void bubble_sort(char **arr, int size)
{
    int i;
    int j;
    char *tmp;

    i = 0;
    while (i < size - 1)
    {
        j = 0;
        while (j < size - i - 1)
        {
            if (strcmp(arr[j], arr[j + 1]) > 0)
            {
                tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
            j++;
        }
        i++;
    }
}

static void print_env_var(char *var)
{
    char *equal = strchr(var, '=');

    if (equal)
    {
        size_t key_len = equal - var;
        char *key = strndup(var, key_len);
        if (!key)
            return;
        write(1, "declare -x ", 11);
        write(1, key, strlen(key));
        write(1, "=\"", 2);
        write(1, equal + 1, strlen(equal + 1));
        write(1, "\"\n", 2);
        free(key);
    }
    else
    {
        write(1, "declare -x ", 11);
        write(1, var, strlen(var));
        write(1, "\n", 1);
    }
}
static void print_sorted_env(char **copy, int size)
{
    int j = 0;

    while (j < size)
    {
        print_env_var(copy[j]);
        j++;
    }
}

void print_export_list(t_env_manager *mgr)
{
    int i;
    int j;

    i = 0;
    while (mgr->vars[i])
        i++;
    char **copy = malloc(sizeof(char *) * (i + 1));
    if (!copy)
        return;
    j = 0;
    while (j < i)
    {
        copy[j] = mgr->vars[j];
        j++;
    }
    copy[j] = NULL;
    bubble_sort(copy, i);
    print_sorted_env(copy, i);
    free(copy);
}

int is_valid_identifier(const char *str)
{
    int i;
    int j;

    i = 0;
    while (str[i] && str[i] != '=')
        i++;

    if (i == 0)
        return 0;
    if (!((str[0] >= 'A' && str[0] <= 'Z') ||
          (str[0] >= 'a' && str[0] <= 'z') ||
           str[0] == '_'))
        return 0;

    j = 1;
    while (j < i)
    {
        if (!((str[j] >= 'A' && str[j] <= 'Z') ||
              (str[j] >= 'a' && str[j] <= 'z') ||
              (str[j] >= '0' && str[j] <= '9') ||
               str[j] == '_'))
            return 0;
        j++;
    }
    return 1;
}

