/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static int	mix(int start, int end, double t)
{
	int		color[2][3];
	int		result[3];
	int		i;

	color[0][0] = (start >> 16) & 0xFF;
	color[0][1] = (start >> 8) & 0xFF;
	color[0][2] = start & 0xFF;
	color[1][0] = (end >> 16) & 0xFF;
	color[1][1] = (end >> 8) & 0xFF;
	color[1][2] = end & 0xFF;
	i = 0;
	while (i < 3)
	{
		result[i] = (int)(color[0][i] + (color[1][i] - color[0][i]) * t);
		i++;
	}
	return ((result[0] << 16) | (result[1] << 8) | result[2]);
}

static void	pick_colors(int shift, int palette[2])
{
	static const int	table[3][2] = {
	{0x000764, 0xFF6B00},
	{0x2E2157, 0x44FFD2},
	{0x0B132B, 0x6FFFE9}
	};

	if (shift < 0)
		shift = -shift;
	shift %= 3;
	palette[0] = table[shift][0];
	palette[1] = table[shift][1];
}

int	color_from_iter(int iter, int max_iter, int shift)
{
	double	t;
	int		palette[2];

	if (iter >= max_iter)
		return (0x000000);
	t = (double)iter / (double)max_iter;
	pick_colors(shift, palette);
	return (mix(palette[0], palette[1], t));
}
