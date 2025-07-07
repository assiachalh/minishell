# include "minishell.h"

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
            if (ft_strcmp(arr[j], arr[j + 1]) > 0)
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

static char *copy_key_from_var(char *var, size_t key_len)
{
    char *key;
    size_t i;

    key = malloc(key_len + 1);
    if (!key)
        return (NULL);
    i = 0;
    while (i < key_len)
    {
        key[i] = var[i];
        i++;
    }
    key[i] = '\0';
    return (key);
}
static void print_env_var(char *var)
{
    char *equal;
    char *key;
    size_t key_len;

    equal = ft_strchr(var, '=');
    if (equal)
    {
        key_len = equal - var;
        key = copy_key_from_var(var, key_len);
        if (!key)
            return;
        write(1, "declare -x ", 11);
        write(1, key, ft_strlen(key));
        write(1, "=\"", 2);
        write(1, equal + 1, ft_strlen(equal + 1));
        write(1, "\"\n", 2);
        free(key);
    }
    else
    {
        write(1, "declare -x ", 11);
        write(1, var, ft_strlen(var));
        write(1, "\n", 1);
    }
}

static void print_sorted_env(char **copy, int size)
{
    int j;

    j = 0;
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
