#include "codexion.h"

int	heap_init(t_heap *h, int capacity)
{
	h->data = malloc(sizeof(t_request) * capacity);
	h->size = 0;
	h->capacity = capacity;
	return (h->data == NULL);
}

void	heap_free(t_heap *h)
{
	free(h->data);
	h->data = NULL;
	h->size = 0;
}

int	heap_less(t_request *a, t_request *b)
{
	if (a->key != b->key)
		return (a->key < b->key);
	return (a->seq < b->seq);
}

void	heap_swap(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	heap_push(t_heap *h, t_request r)
{
	int	i;
	int	parent;

	i = h->size++;
	h->data[i] = r;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!heap_less(&h->data[i], &h->data[parent]))
			break ;
		heap_swap(&h->data[i], &h->data[parent]);
		i = parent;
	}
}
