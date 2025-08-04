/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irakdemi <irakdemi@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 14:35:18 by irakdemi          #+#    #+#             */
/*   Updated: 2025/08/02 15:07:08 by irakdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdarg.h>

int	ft_putchar(char a)
{
	if (write(1, &a, 1) == -1)
		return (-1);
	return (1);
}

static int	ft_check(char a)
{
	return (a == 'c' || a == 'd' || a == 'i' || a == 'u' || a == '%' || a == 's'
		|| a == 'x' || a == 'X' || a == 'p' || a == '\0');
}

static int	ft_format(va_list argument, char a)
{
	if (a == 'c')
		return (ft_putchar(va_arg(argument, int)));
	else if (a == 'd' || a == 'i')
		return (ft_format_int_signed(va_arg(argument, int)));
	else if (a == 'u')
		return (ft_format_int_unsigned(va_arg(argument, unsigned int), 'u'));
	else if (a == 's')
		return (ft_putstr(va_arg(argument, char *)));
	else if (a == '%')
		return (ft_putchar('%'));
	else if (a == 'x' || a == 'X')
		return (ft_format_int_unsigned(va_arg(argument, unsigned int), a));
	else if (a == 'p')
		return (ft_point(va_arg(argument, unsigned long), 1));
	else if (a == '\0')
		return (-1);
	else
		return (0);
	return (-1);
}

int	ft_printf(const char *s, ...)
{
	va_list	a;
	int		i;
	int		l;
	int		t;

	if (!s)
		return (-1);
	va_start(a, s);
	i = -1;
	l = 0;
	while (s[++i])
	{
		if (s[i] == '%' && ft_check(s[i + 1]))
			t = ft_format(a, s[++i]);
		else
			t = ft_putchar(s[i]);
		if (t == -1)
		{
			va_end(a);
			return (-1);
		}
		l += t;
	}
	va_end(a);
	return (l);
}
