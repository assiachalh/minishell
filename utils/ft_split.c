# include "minishell.h"

static int count_words(const char *s, char c)
{
    int i;
    int count;
    int in_word;

    i = 0;
    count = 0;
    in_word = 0;
    while (s[i])
    {
        if (s[i] != c && in_word == 0)
        {
            count++;
            in_word = 1;
        }
        else if (s[i] == c)
            in_word = 0;
        i++;
    }
    return (count);
}

static char *fill_word(const char *s, char c)
{
    int len;
    int i;
    char *str;

    len = 0;
    i = 0;
    while (s[len] && s[len] != c)
        len++;
    str = (char *)malloc(len + 1);
    if (!str)
        return (NULL);
    while (i < len)
    {
        str[i] = s[i];
        i++;
    }
    str[i] = '\0';
    return (str);
}

static void ft_free(char **result)
{
    int i;

    i = 0;
    while (result[i])
    {
        free(result[i]);
        i++;
    }
    free(result);
}

static char **fill_result(char **result, const char *s, char c)
{
    int i;
    int j;
    int start;

    i = 0;
    j = 0;
    while (s[i])
    {
        while (s[i] == c && s[i])
            i++;
        start = i;
        while (s[i] && s[i] != c)
            i++;
        if (i > start)
        {
            result[j] = fill_word(s + start, c);
            if (!result[j])
            {
                ft_free(result);
                return (NULL);
            }
            j++;
        }
    }
    result[j] = NULL;
    return (result);
}

char **ft_split(const char *s, char c)
{
    char **result;
    int word_count;

    if (!s)
        return (NULL);
    word_count = count_words(s, c);
    result = (char **)malloc(sizeof(char *) * (word_count + 1));
    if (!result)
        return (NULL);
    return (fill_result(result, s, c));
}
