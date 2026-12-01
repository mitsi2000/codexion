#include "codexion.h"

void	heap_sift_down(t_heap *h, int i)
{
	int	left;
	int	smallest;

	while (1)
	{
		left = 2 * i + 1;
		smallest = i;
		if (left < h->size && heap_less(&h->data[left], &h->data[smallest]))
			smallest = left;
		if (left + 1 < h->size
			&& heap_less(&h->data[left + 1], &h->data[smallest]))
			smallest = left + 1;
		if (smallest == i)
			break ;
		heap_swap(&h->data[i], &h->data[smallest]);
		i = smallest;
	}
}

t_request	heap_pop(t_heap *h)
{
	t_request	top;

	top = h->data[0];
	h->size--;
	h->data[0] = h->data[h->size];
	heap_sift_down(h, 0);
	return (top);
}
