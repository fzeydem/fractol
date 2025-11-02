/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static void	destroy_display(void *mlx)
{
	if (mlx)
	{
		mlx_destroy_display(mlx);
		free(mlx);
	}
}

int	app_init(t_app *app)
{
	app->mlx = mlx_init();
	if (!app->mlx)
		return (0);
	app->win = mlx_new_window(app->mlx, WIDTH, HEIGHT, "fract'ol");
	if (!app->win)
		return (0);
	app->max_iter = 80;
	app->color_shift = 0;
	set_default_view(app);
	app->img.img = NULL;
	image_create(app);
	return (app->img.img != NULL);
}

void	image_create(t_app *app)
{
	app->img.img = mlx_new_image(app->mlx, WIDTH, HEIGHT);
	if (!app->img.img)
		return ;
	app->img.addr = mlx_get_data_addr(app->img.img, &app->img.bpp,
			&app->img.line_len, &app->img.endian);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;
	int		offset;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	offset = y * img->line_len + x * (img->bpp / 8);
	dst = img->addr + offset;
	*(unsigned int *)dst = (unsigned int)color;
}

int	app_destroy(t_app *app, int exit_code)
{
	if (app->img.img)
		mlx_destroy_image(app->mlx, app->img.img);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	destroy_display(app->mlx);
	exit(exit_code);
	return (exit_code);
}
