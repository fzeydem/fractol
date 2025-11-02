/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static int	set_julia(t_app *app, char **av)
{
	int	ok_re;
	int	ok_im;

	app->type = FRACT_JULIA;
	app->julia.re = ft_atod(av[2], &ok_re);
	app->julia.im = ft_atod(av[3], &ok_im);
	if (!ok_re || !ok_im)
		return (0);
	return (1);
}

static int	set_burning(t_app *app, int ac, char **av)
{
	if (ac == 2 && ft_strcmp(av[1], "burning") == 0)
	{
		app->type = FRACT_BURNING;
		return (1);
	}
	(void)av;
	return (0);
}

int	parse_args(t_app *app, int ac, char **av)
{
	if (ac == 2 && ft_strcmp(av[1], "mandelbrot") == 0)
	{
		app->type = FRACT_MANDEL;
		return (1);
	}
	if (ac == 4 && ft_strcmp(av[1], "julia") == 0)
		return (set_julia(app, av));
	if (set_burning(app, ac, av))
		return (1);
	return (0);
}

void	print_usage(void)
{
	ft_putendl_fd("Kullanim:", 1);
	ft_putendl_fd("  ./fractol mandelbrot", 1);
	ft_putendl_fd("  ./fractol julia <re> <im>", 1);
	ft_putendl_fd("  ./fractol burning", 1);
	ft_putendl_fd("Ornek:", 1);
	ft_putendl_fd("  ./fractol julia -0.8 0.156", 1);
}
