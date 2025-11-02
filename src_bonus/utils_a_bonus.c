/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_a_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static const char	*skip_spaces(const char *s)
{
	while (*s && ft_isspace(*s))
		s++;
	return (s);
}

static double	read_integer(const char **s)
{
	double	value;

	value = 0.0;
	while (ft_isdigit(**s))
		value = value * 10.0 + (*((*s)++) - '0');
	return (value);
}

static double	read_fraction(const char **s, double *divisor)
{
	double	value;

	value = 0.0;
	while (ft_isdigit(**s))
	{
		value = value * 10.0 + (*((*s)++) - '0');
		*divisor *= 10.0;
	}
	return (value);
}

double	ft_atod(const char *s, int *ok)
{
	long	sign;
	double	intp;
	double	frac;
	double	divisor;

	sign = 1;
	divisor = 1.0;
	*ok = 1;
	s = skip_spaces(s);
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	if (!ft_isdigit(*s) && *s != '.')
		return (*ok = 0, 0.0);
	intp = read_integer(&s);
	if (*s == '.')
		s++;
	frac = read_fraction(&s, &divisor);
	return (sign * (intp + frac / divisor));
}
