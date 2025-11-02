/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static int	start_app(t_app *app, int ac, char **av)
{
	if (!parse_args(app, ac, av))
	{
		print_usage();
		return (0);
	}
	if (!app_init(app))
	{
		ft_putendl_fd("mlx init hatasi", 2);
		return (0);
	}
	draw_fractal(app);
	mlx_hook(app->win, 2, (1L << 0), hook_key, app);
	mlx_hook(app->win, 17, 0, hook_close, app);
	mlx_mouse_hook(app->win, hook_mouse, app);
	mlx_loop(app->mlx);
	return (1);
}

int	main(int ac, char **av)
{
	t_app	app;

	if (!start_app(&app, ac, av))
		return (1);
	return (0);
}
