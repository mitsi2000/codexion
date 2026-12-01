#include "codexion.h"

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		ret;

	memset(&sim, 0, sizeof(sim));
	if (parse_args(argc, argv, &sim.cfg))
		return (EXIT_FAILURE);
	if (init_sim(&sim))
	{
		fprintf(stderr, "error: initialization failed\n");
		return (EXIT_FAILURE);
	}
	ret = run_simulation(&sim);
	destroy_sim(&sim);
	return (ret);
}
