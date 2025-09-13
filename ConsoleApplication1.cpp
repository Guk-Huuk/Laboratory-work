#include <iostream>

using namespace std;


//Вывод массива
void Print_Array(const int arr[], int n) {
	for (int i = 0; i < n; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}

//Функция копирования оригинального массива
int* Copy_Array(const int arr[], int n) {
	int* copy = new int[n];
	for (int i = 0; i < n; i++) {
		copy[i] = arr[i];
	}
	return copy;
}

//Простой Обмен
int* Bubble_Sort(const int arr[],int n) {
	int* copy = Copy_Array(arr, n);
	for (int i = 0; i < n - 1; i++)// цикл прохода по всему массиву 
	{
		for (int j = 0; j < n - 1 - i; j++)// цикл сравнения и перестановки соседних элементов
		{
			if (copy[j] > copy[j + 1])// сравниваем элементы
				swap(copy[j], copy[j + 1]);// переставляем 
		}
	}
	return copy;
}

// Простой выбор
int* Simple_Select(const int arr[], int n) {
	int* copy = Copy_Array(arr, n);
	for (int i = 0; i < n - 1; i++)
	{
		int min_index = i;  // Индекс минимального элемента массива
		for (int j = i + 1; j < n; j++)
		{
			if (copy[j] < copy[min_index])  // Находим минимальный элемент
				min_index = j;            // Записываем новый индекс минимума
		}
		swap(copy[i], copy[min_index]);  // Меняем местами элементы по индексам
	}
	return copy;
}

// Простая вставка
int* Simple_Insertion(const int arr[], int n) {
	int* copy = Copy_Array(arr, n);
	for (int i = 1; i < n; i++)
	{
		int j = i - 1; // индекс элемента отсортированной части
		int selected = copy[i];// Выбранный элемент для вставки
		while (j >= 0 && copy[j] > selected)//пока J не дошел до левой границы и элементы отсортированной части больше selected
		{
			copy[j + 1] = copy[j];// сдвигаем все элементы вправо
			j--;// двигаемся влево
		}
		copy[j + 1] = selected;// когда найдем элемент меньше selected вставим перед ним его
	}
	return copy;
}
// Бинарная вставка 
int* Binary_Insertion(const int arr[], int n) {
	int* copy = Copy_Array(arr, n);
	
	for (int i = 1; i < n; i++)
	{
		int j = i - 1; // индекс элемента отсортированной части
		int selected = copy[i];// Выбранный элемент для вставки
		int ind;// Место для вставки
		// Найдем место для вставки 
		int l = 0, r = j;
		while (l <= r) {
			int mid = (l + r) / 2;

			if (copy[mid] == selected) {
				ind = mid + 1; // Вставляем после одинакового элемента
				break;
			}
			else if (copy[mid] < selected) {
				l = mid + 1; // Ищем в правой половине
			}
			else {
				r = mid - 1; // Ищем в левой половине
			}
		}
		if (l>r)
			ind = l;

		while (j >= ind)// сдвигаем все элементы вправо
		{
			copy[j + 1] = copy[j];
			j--;// двигаемся влево
		}
		copy[ind] = selected;// 
	}
	return copy;
}
// Шейкер сортировка
int* Shaker_Sort(const int arr[], int n) {
	int* copy = Copy_Array(arr, n);
	int l = 0, r = n - 1;// Обозначаем границы
	while (l<r)// Пока границы не сомкнутся
	{
		int ind = l;
		for (int i = l; i < r; i++)
		{
			if (copy[i] > copy[i + 1]) {
				swap(copy[i], copy[i + 1]);
				ind = i;
			}
		}
		r = ind;
		if (l >= r) break;// если массив отсортирован
		for (int i = r; i > l; i--)
		{
			if (copy[i] < copy[i - 1]) {
				swap(copy[i], copy[i - 1]);
				ind = i;
			}
		}
		l = ind;
	}
	return copy;
}
// Быстрая сортировка
int* Quick_Sort() {

}
// Пирамидальная сортировка
int* Piramid_Sort() {

}

int main()
{
	int original[30] = { 34, 93, 74, 52, 37, 78, 29, 87, 2, 13, 43, 25, 22, 85, 100, 74, 58, 25, 47, 50, 20, 2, 11, 92, 58, 76, 28, 27, 31, 59 };
	int n = size(original);

	cout << "Original array: ";
	Print_Array(original, n);
	cout << endl;

	// Каждая функция сама создает копию и возвращает ее
	int* bubbleSorted = Bubble_Sort(original, n);
	cout << "Bubble sort:    ";
	Print_Array(bubbleSorted, n);

	int* selectSorted = Simple_Select(original, n);
	cout << "Select sort:    ";
	Print_Array(selectSorted, n);

	int* insertSorted = Simple_Insertion(original, n);
	cout << "Insertion sort: ";
	Print_Array(insertSorted, n);

	int* binarySorted = Binary_Insertion(original, n);
	cout << "Binary sort:    ";
	Print_Array(binarySorted, n);

	int* shakerSorted = Shaker_Sort(original, n);
	cout << "Shaker sort:    ";
	Print_Array(shakerSorted, n);

	// Оригинал не изменился
	cout << "Original after: ";
	Print_Array(original, n);

	// Освобождаем память
	delete[] bubbleSorted;
	delete[] selectSorted;
	delete[] insertSorted;
	delete[] binarySorted;
	delete[] shakerSorted;

	return 0;
}