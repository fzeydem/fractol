/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_BONUS_H
# define FRACTOL_BONUS_H

# include <math.h>
# include <stdlib.h>
# include <unistd.h>
# include <mlx.h>

# define WIDTH 800
# define HEIGHT 600

# define KEY_ESC 65307
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_DOWN 65364
# define KEY_UP 65362
# define KEY_COLOR 99
# define KEY_ITER_INC 61
# define KEY_ITER_DEC 45
# define KEY_ITER_INC_KP 65451
# define KEY_ITER_DEC_KP 65453

typedef struct s_complex
{
	double	re;
	double	im;
}	t_complex;

typedef enum e_type
{
	FRACT_MANDEL,
	FRACT_JULIA,
	FRACT_BURNING
}	t_type;

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_view
{
	double	min_re;
	double	max_re;
	double	min_im;
	double	max_im;
}	t_view;

typedef struct s_app
{
	void		*mlx;
	void		*win;
	t_img		img;
	t_view		view;
	int			max_iter;
	int			color_shift;
	t_type		type;
	t_complex	julia;
}	t_app;

size_t	ft_strlen(const char *s);
int		ft_strcmp(const char *a, const char *b);
int		ft_isdigit(int c);
int		ft_isspace(int c);
double	ft_atod(const char *s, int *ok);
void	ft_putstr_fd(const char *s, int fd);
void	ft_putendl_fd(const char *s, int fd);

int		parse_args(t_app *app, int ac, char **av);
void	print_usage(void);

int		app_init(t_app *app);
void	image_create(t_app *app);
void	put_pixel(t_img *img, int x, int y, int color);
int		app_destroy(t_app *app, int exit_code);

void	set_default_view(t_app *app);
void	draw_fractal(t_app *app);

int		mandelbrot_iter(t_complex c, int max_iter);
int		julia_iter(t_complex z, t_complex c, int max_iter);
int		burning_ship_iter(t_complex c, int max_iter);
int		color_from_iter(int iter, int max_iter, int shift);

int		hook_key(int keycode, t_app *app);
int		hook_mouse(int button, int x, int y, t_app *app);
int		hook_close(t_app *app);

#endif
