/*#include "minishell.h"

char *remove_quotes(char *str)
{
	int len = ft_strlen(str);
	if (len < 2)
		return ft_strdup(str);
	return ft_substr(str, 1, len - 2);
}

char *ft_quotes(char *value_token)
{
	char *result = NULL;
	char *tmp = NULL;
	int len;

	if (!value_token)
		return NULL;
	len = ft_strlen(value_token);
	if (len >= 2 && value_token[0] == '\'' && value_token[len - 1] == '\'')
		result = remove_quotes(value_token); // No expansion inside ''
	else if (len >= 2 && value_token[0] == '"' && value_token[len - 1] == '"')
	{
		tmp = remove_quotes(value_token);
		if (!tmp)
			return NULL;
		result = expand_variable(tmp, 0); // Expand inside ""
		free(tmp);
	}
	else
		result = expand_variable(value_token, 0); // No quotes
	return result;
}*/