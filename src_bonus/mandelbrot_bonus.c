/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mandelbrot_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

int	mandelbrot_iter(t_complex c, int max_iter)
{
	int		i;
	double	zr;
	double	zi;
	double	tmp;

	zr = 0.0;
	zi = 0.0;
	i = 0;
	while (i < max_iter && (zr * zr + zi * zi) <= 4.0)
	{
		tmp = zr * zr - zi * zi + c.re;
		zi = 2.0 * zr * zi + c.im;
		zr = tmp;
		i++;
	}
	return (i);
}
