#include <iostream>
#include <stdlib.h>
#include <time.h>

using namespace std;

//Сортировка выбором
template <typename T,typename L > void SelectSort(T Array[],L Size,bool Type=false);
//размер может быть разным и второй параметр нужен для разного параметра типа данных размера для универсальности функции

//Пузырьковая сортировка
template <typename T, typename L > void BabbleSort(T Array[], L Size, bool Type = false);

//Сортировка Шелла
template <typename T, typename L > void ShellSort(T Array[], L Size, bool Type = false);

int main()
{
	system("chcp 1251 > NUL");
	srand(time(NULL));

	cout << "Программа сортировки массива" << endl;
	const short Size = 14;
	int Array[Size]{};
	bool Type = false;//Если тру по убыванию, если фолс по возрастанию

	for (short i = 0; i < Size; i++)
	{
		Array[i] = rand() % (100 - (-99)) - 99;
		cout << "A[" << i << "]=" << Array[i] << "; ";
	}
	cout <<endl<< R"(Выберите как отсортировать массив
0- от меньшего к большему
1- от большего к меньшему)" << endl; cin >> Type;

	//Вызов функции сортировки
	//SelectSort(Array,Size,Type);
	//BabbleSort(Array, Size, Type);
	ShellSort(Array, Size, Type);

	//Вывод отсортированного массива
	for (short i = 0; i < Size; i++)
	{
		cout << "A[" << i << "]=" << Array[i] << "; ";
	}


}


template <typename T, typename L>
void SelectSort(T Array[], L Size, bool Type)
{

	L i = 0, j = 0, k = 0;//2 первых для цикла, К - фиксирует индекс минимального эл-та
	T temp = 0;

	//Цикл прохода по массиву 
	for (i = 0; i < Size - 1; i++)
	{
		k = i;//запоминаем индекс элемента последовательности
		temp = Array[k];//кладем в буфферную переменную проверяемую как эталлон значение

		//Цикл действия 
		for (j = i + 1; j < Size; j++)
		{
			//1 вариант 
			/*
			if (Type)//if type =true
			{
				if (Array[j] < temp)
				{
					k = j;
					temp = Array[j];
				}

			}
			else
			{
				if (Array[j] > temp)
				{
					k = j;
					temp = Array[j];
				}

			}*/


			//2 вариант
			if (Type ? Array[j] > temp: Array[j] < temp)
			{
				k = j;
				temp = Array[j];
			}
		}
		Array[k] = Array[i]; //на место массива с минимальным значением
		Array[i] = temp;
	}

}



//Пузырьковая сортировка сравнивает по парам, рядом стоящих. Тот который меньше должен стоять ближе к концу, меняет местами тоже пары
template<typename T, typename L>
void BabbleSort(T Array[], L Size, bool Type)
{
	//Цикл прохода
	L i = 0, j = 0, k = 0;

	//К считает кол-во перемещений 
	//i кол-во проходов
	// J сравнивает элементы
	T temp = 0;
	for (i = 0; i < Size; i++)
	{
		k = 0;
		//Цикл действий
		for (j = Size - 1; j > i; j--)
		{
			if (Type ? Array[j] > Array[j - 1]: Array[j] < Array[j - 1])
			{
				temp = Array[j];
				Array[j] = Array[j - 1];
				Array[j - 1] = temp;
				k++;
			}
		}
		if (k == 0) return;

	}


}

//Реализация сортировки Шелла
template<typename T, typename L>
void ShellSort(T Array[], L Size, bool Type)
{
	L i = 0, j = 0, step = 0;
	T temp = 0;

	for (step = Size / 2; step > 0; step /= 2)
	{
		for (i = step; i < Size; i++)
		{//Array[j + step] > Array[j] c этим надо разобраться 
			for (j = i - step; j >= 0 && (Type?Array[j + step] > Array[j]: Array[j + step] < Array[j]); j -= step)
			{
					temp = Array[j];
					Array[j] = Array[j + step];
					Array[j +step] = temp;
			}
		}
	}
}


