#include "minishell.h"

void	print_tokens(t_token *head)
{
	t_token	*current;
	int		i;
	char	*type_names[] = {"WORD", "PIPE", "REDI_IN", "REDI_OUT",
			"REDI_APPEND", "REDI_HEREDOC"};

	current = head;
	i = 1;
	printf("******* TOKENS **********\n");
	while (current)
	{
		printf("Token %d --> %s == [%s]\n", i, type_names[current->type],
			current->value);
		current = current->next;
		i++;
	}
	printf("***************\n");
}

