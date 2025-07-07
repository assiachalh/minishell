# include "minishell.h"

int is_valid_numeric(const char *str)
{
    int i = 0;

    if (!str || str[0] == '\0')
        return 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    if (str[i] == '\0') // only '+' or '-' is invalid
        return 0;

    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return 0;
        i++;
    }
    return 1;
}

int check_exit_overflow(int sign, unsigned long long num, int digit)
{
    unsigned long long max;

    if (sign == 1)
        max = 9223372036854775807ULL;   // LLONG_MAX
    else
        max = 9223372036854775808ULL;   // -LLONG_MIN as positive

    if (num > max / 10)
        return 1;
    if (num == max / 10 && (unsigned long long)digit > max % 10)
        return 1;
    return 0;
}

int convert_digits(const char *str, int sign, unsigned long long *num)
{
    int i = 0;
    int digit;

    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
        {
            g_exit_status = 1;
            return 0;
        }
        digit = str[i] - '0';
        if (check_exit_overflow(sign, *num, digit))
        {
            g_exit_status = 1;
            return 0;
        }
        *num = *num * 10 + digit;
        i++;
    }
    return 1;
}


void assign_value(int sign, unsigned long long num, long long *value)
{
    if (sign == 1)
        *value = (long long)num;
    else
        *value = -((long long)num);
}

int convert_to_long_long(const char *str, long long *value)
{
    int sign;
    unsigned long long num;

    sign = 1;
    num = 0;
    if (!str || !*str)
    {
        g_exit_status = 1;
        return 0;
    }
    if (str[0] == '-' || str[0] == '+')
    {
        if (str[0] == '-')
            sign = -1;
        str++;
    }
    if (!convert_digits(str, sign, &num))
    {
        g_exit_status = 1;
        return 0;
    }
    assign_value(sign, num, value);
    g_exit_status = 0;
    return 1;
}

