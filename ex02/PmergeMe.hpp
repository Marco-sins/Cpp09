#pragma once

#include <iostream>
#include <vector>
#include <deque>
#include <cstddef>

struct FordJohnsonPending
{
	int value;
	int partner;
};

template <typename T>
void insertValue(T &chain, int value, typename T::iterator end)
{
	// Se busca únicamente dentro del prefijo permitido por Ford-Johnson.
	typename T::iterator begin = chain.begin();
	while (begin != end)
	{
		typename T::iterator middle = begin + (end - begin) / 2;
		if (*middle < value)
			begin = middle + 1;
		else
			end = middle;
	}
	chain.insert(begin, value);
}

std::vector<std::size_t> jacobsthalOrder(std::size_t count)
{
	std::vector<std::size_t> order;
	if (count == 0)
		return order;

	// El primer elemento pendiente se inserta siempre el primero.
	order.push_back(0);
	std::size_t previous = 1;
	std::size_t current = 3;
	std::size_t start = 1;
	while (start < count)
	{
		std::size_t end = current - 1;
		if (end >= count)
			end = count - 1;
		for (std::size_t index = end; index >= start; --index)
			order.push_back(index);
		start = current;
		std::size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return order;
}

template <typename T>
void fordJohnsonSort(T &cont)
{
	if (cont.size() < 2)
		return;

	T winners;
	std::vector<FordJohnsonPending> pending;
	std::size_t index = 0;
	while (index + 1 < cont.size())
	{
		int first = cont[index];
		int second = cont[index + 1];
		if (first < second)
		{
			FordJohnsonPending item = {first, second};
			pending.push_back(item);
			winners.push_back(second);
		}
		else
		{
			FordJohnsonPending item = {second, first};
			pending.push_back(item);
			winners.push_back(first);
		}
		index += 2;
	}

	// La cadena principal se ordena recursivamente usando los ganadores.
	fordJohnsonSort(winners);
	T chain = winners;
	// Los pendientes deben seguir el mismo orden que sus ganadores asociados.
	for (std::size_t left = 1; left < pending.size(); ++left)
	{
		FordJohnsonPending current = pending[left];
		std::size_t right = left;
		while (right > 0 && pending[right - 1].partner > current.partner)
		{
			pending[right] = pending[right - 1];
			--right;
		}
		pending[right] = current;
	}

	// b1 se coloca antes del primer ganador; después se usa Jacobsthal.
	if (!pending.empty())
		insertValue(chain, pending[0].value, chain.begin());
	std::vector<std::size_t> order = jacobsthalOrder(pending.size());
	for (std::size_t position = 1; position < order.size(); ++position)
	{
		FordJohnsonPending current = pending[order[position]];
		typename T::iterator limit = chain.begin();
		while (limit != chain.end() && *limit < current.partner)
			++limit;
		insertValue(chain, current.value, limit);
	}

	// Si la cantidad original era impar, el último elemento queda pendiente.
	if (index < cont.size())
		insertValue(chain, cont[index], chain.end());
	cont = chain;
}
