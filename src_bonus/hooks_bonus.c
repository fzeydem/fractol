/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static double	clamp_ratio(double value)
{
	if (value < 0.0)
		return (0.0);
	if (value > 1.0)
		return (1.0);
	return (value);
}

static void	zoom_focus(t_app *app, double factor, int x, int y)
{
	double	size[2];
	double	point[2];
	double	ratio[2];

	if (factor <= 0.0)
		return ;
	size[0] = (app->view.max_re - app->view.min_re) * factor;
	size[1] = (app->view.max_im - app->view.min_im) * factor;
	ratio[0] = clamp_ratio((double)x / (double)WIDTH);
	ratio[1] = clamp_ratio((double)y / (double)HEIGHT);
	point[0] = app->view.min_re
		+ (app->view.max_re - app->view.min_re) * ratio[0];
	point[1] = app->view.max_im
		- (app->view.max_im - app->view.min_im) * ratio[1];
	app->view.min_re = point[0] - ratio[0] * size[0];
	app->view.max_re = app->view.min_re + size[0];
	app->view.max_im = point[1] + ratio[1] * size[1];
	app->view.min_im = app->view.max_im - size[1];
}

static void	update_iteration(t_app *app, int keycode)
{
	if (keycode == KEY_COLOR)
		app->color_shift++;
	if (keycode == KEY_ITER_INC || keycode == KEY_ITER_INC_KP)
		app->max_iter += 10;
	else if ((keycode == KEY_ITER_DEC || keycode == KEY_ITER_DEC_KP)
		&& app->max_iter > 20)
		app->max_iter -= 10;
}

int	hook_mouse(int button, int x, int y, t_app *app)
{
	if (button == 4)
		zoom_focus(app, 0.8, x, y);
	else if (button == 5)
		zoom_focus(app, 1.25, x, y);
	else
		return (0);
	draw_fractal(app);
	return (0);
}

int	hook_key(int keycode, t_app *app)
{
	double	step;

	if (keycode == KEY_ESC)
		app_destroy(app, 0);
	if (keycode == KEY_LEFT || keycode == KEY_RIGHT)
	{
		step = (app->view.max_re - app->view.min_re) * 0.05;
		if (keycode == KEY_LEFT)
			step = -step;
		app->view.min_re += step;
		app->view.max_re += step;
	}
	if (keycode == KEY_DOWN || keycode == KEY_UP)
	{
		step = (app->view.max_im - app->view.min_im) * 0.05;
		if (keycode == KEY_DOWN)
			step = -step;
		app->view.min_im += step;
		app->view.max_im += step;
	}
	update_iteration(app, keycode);
	draw_fractal(app);
	return (0);
}
