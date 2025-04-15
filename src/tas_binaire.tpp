#ifndef _TASBIN_CPP_
#define _TASBIN_CPP_

#include <vector>

template <class E>
struct TasBinaire
{
    std::vector<E> tab;

    int getEnfantMin(int index);
    int getParent(int index);
    void insert(E element);
    E retirer();
    int size = 0;
};

template<class E>
int TasBinaire<E>::getEnfantMin(int index)
{
    if(2*index+1 < tab.size() && tab[2*index+1] > tab[2*index+1])
    {
        return 2*index+1;
    }
    return 2*index + 2;
}

template<class E>
int TasBinaire<E>::getParent(int index)
{
    return (index-1)/2;
}

template<class E>
void TasBinaire<E>::insert(E element)
{
    int index = tab.size();
    int parent = getParent(index);

    while(index > 0 && tab[parent] < element)
    {
        index = parent;
        parent = getParent(index);
    }
    tab.insert(tab.begin() + index, element);
    size++;
}

template <class E>
E TasBinaire<E>::retirer()
{
    E res = tab.front();
    tab.erase(tab.begin(), tab.begin() + 1);
    E valeur = tab.front();
    if(tab.size() > 0)
    {
        int index = 0;
        int child = getEnfantMin(index);
        while(child < tab.size() && tab[child] > valeur)
        {
            tab[index] = tab[child];
            index = child;
            child = getEnfantMin(index);
        }
        tab[index] = valeur;
    }
    size--;
    return res;
}

#endif