/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_func.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: irakdemi <irakdemi@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 14:36:37 by irakdemi          #+#    #+#             */
/*   Updated: 2025/08/04 15:27:28 by irakdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_putstr(char *s)
{
	int	i;
	int	ret;

	if (!s)
		return (write(1, "(null)", 6));
	i = 0;
	while (s[i])
	{
		ret = write(1, &s[i], 1);
		if (ret == -1)
			return (-1);
		i++;
	}
	return (i);
}

int	ft_point(unsigned long a, int b)
{
	int	count;
	int	tmp;

	count = 0;
	if (!a)
		return (ft_putstr("(nil)"));
	if (b == 1)
	{
		tmp = ft_putstr("0x");
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (a >= 16)
	{
		tmp = ft_point(a / 16, 0);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (write(1, &"0123456789abcdef"[a % 16], 1) == -1)
		return (-1);
	return (count + 1);
}

int	ft_unsigned(unsigned int a)
{
	int	len;
	int	tmp;

	len = 0;
	if (a >= 10)
	{
		tmp = ft_unsigned(a / 10);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (write(1, &"0123456789"[a % 10], 1) == -1)
		return (-1);
	return (len + 1);
}

int	ft_format_int_signed(int a)
{
	int	count;

	count = 0;
	if (a == -2147483648)
		return (write(1, "-2147483648", 11));
	if (a < 0)
	{
		count += write(1, "-", 1);
		a = -a;
	}
	if (a >= 10)
		count += ft_format_int_signed(a / 10);
	if (write(1, &"0123456789"[a % 10], 1) == -1)
		return (-1);
	return (count + 1);
}

int	ft_format_int_unsigned(unsigned long a, char f)
{
	int		count;
	int		base;
	int		tmp;
	char	*hex;

	count = 0;
	tmp = 0;
	if (f == 'x')
		hex = "0123456789abcdef";
	else
		hex = "0123456789ABCDEF";
	if (f == 'x' || f == 'X')
		base = 16;
	else
		base = 10;
	if (a >= (unsigned long)base)
	{
		tmp = ft_format_int_unsigned(a / base, f);
		if (tmp == -1)
			return (-1);
		count += tmp;
	}
	if (write(1, &hex[a % base], 1) == -1)
		return (-1);
	return (count + 1);
}
