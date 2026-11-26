//go:build ignore
// +build ignore
package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"

	"lr3_go/structures"
)

const (
	BIN_FILE = "data.bin"
	JSON_FILE = "data.json"
)

var stdin = bufio.NewReader(os.Stdin)

func readLine(prompt string) string {
	fmt.Print(prompt)
	line, _ := stdin.ReadString('\n')
	return strings.TrimRight(line, "\r\n")
}

func readInt(prompt string) int {
	for {
		s := readLine(prompt)
		if s == "" {
			return 0
		}
		v, err := strconv.Atoi(s)
		if err != nil {
			fmt.Println("Error: enter a number")
			continue
		}
		return v
	}
}

func pickFormat() (path string, isText bool) {
	f := strings.ToLower(strings.TrimSpace(readLine("Формат сохранения (bin/json): ")))
	if f == "json" {
		return JSON_FILE, true
	}
	return BIN_FILE, false
}

func save(s structures.Serializable, path string, isText bool) error {
	if isText {
		return s.SaveText(path)
	}
	return s.SaveBinary(path)
}

func load(s structures.Serializable, path string, isText bool) error {
	if isText {
		return s.LoadText(path)
	}
	return s.LoadBinary(path)
}

func reportSave(label, path string, err error) {
	if err != nil {
		fmt.Printf("[Сериализация] %s: ОШИБКА: %v\n", label, err)
		return
	}
	fmt.Printf("[Сериализация] %s сохранена в %s\n", label, path)
}

func reportLoad(label string, err error) {
	if err != nil {
		fmt.Printf("[Десериализация] %s: ОШИБКА: %v\n", label, err)
		return
	}
	fmt.Printf("[Десериализация] %s загружена\n", label)
}


func demoArray() {
	a := structures.NewDynamicArray()
	n := readInt("Сколько элементов добавить в массив: ")
	for i := 0; i < n; i++ {
		a.PushBack(readLine(fmt.Sprintf("Введите элемент %d: ", i+1)))
	}
	fmt.Printf("Размер: %d\n", a.Size())
	fmt.Print("Элементы: ")
	for i := 0; i < a.Size(); i++ {
		v, _ := a.Get(i)
		fmt.Printf("%s ", v)
	}
	fmt.Println()

	path, isText := pickFormat()
	reportSave("Динамический массив", path, save(a, path, isText))

	loaded := structures.NewDynamicArray()
	reportLoad("Динамический массив", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
	fmt.Print("Элементы загруженной структуры: ")
	for i := 0; i < loaded.Size(); i++ {
		v, _ := loaded.Get(i)
		fmt.Printf("%s ", v)
	}
	fmt.Println()
}

func demoSinglyList() {
	l := structures.NewSinglyList()
	n := readInt("Сколько элементов добавить в односвязный список: ")
	for i := 0; i < n; i++ {
		l.PushBack(readLine(fmt.Sprintf("Введите элемент %d: ", i+1)))
	}
	fmt.Printf("Размер: %d\n", l.Size())

	path, isText := pickFormat()
	reportSave("Односвязный список", path, save(l, path, isText))

	loaded := structures.NewSinglyList()
	reportLoad("Односвязный список", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
}

func demoDoublyList() {
	l := structures.NewDoublyList()
	n := readInt("Сколько элементов добавить в двусвязный список: ")
	for i := 0; i < n; i++ {
		l.PushBack(readLine(fmt.Sprintf("Введите элемент %d: ", i+1)))
	}
	fmt.Printf("Размер: %d\n", l.Size())

	path, isText := pickFormat()
	reportSave("Двусвязный список", path, save(l, path, isText))

	loaded := structures.NewDoublyList()
	reportLoad("Двусвязный список", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
}

func demoStack() {
	s := structures.NewStack()
	n := readInt("Сколько элементов положить в стек: ")
	for i := 0; i < n; i++ {
		s.Push(readLine(fmt.Sprintf("Введите элемент %d: ", i+1)))
	}
	fmt.Printf("Размер: %d\n", s.Size())
	if !s.Empty() {
		top, _ := s.Top()
		fmt.Printf("Верхний элемент (top): %s\n", top)
	}

	path, isText := pickFormat()
	reportSave("Стек", path, save(s, path, isText))

	loaded := structures.NewStack()
	reportLoad("Стек", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
	if !loaded.Empty() {
		top, _ := loaded.Top()
		fmt.Printf("Верхний элемент загруженной структуры: %s\n", top)
	}
}

func demoQueue() {
	q := structures.NewQueue()
	n := readInt("Сколько элементов поставить в очередь: ")
	for i := 0; i < n; i++ {
		q.Push(readLine(fmt.Sprintf("Введите элемент %d: ", i+1)))
	}
	fmt.Printf("Размер: %d\n", q.Size())
	if !q.Empty() {
		front, _ := q.Front()
		fmt.Printf("Первый элемент (front): %s\n", front)
	}

	path, isText := pickFormat()
	reportSave("Очередь", path, save(q, path, isText))

	loaded := structures.NewQueue()
	reportLoad("Очередь", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
	if !loaded.Empty() {
		front, _ := loaded.Front()
		fmt.Printf("Первый элемент загруженной структуры: %s\n", front)
	}
}

func demoHashTable() {
	h := structures.NewHashTable(10)
	n := readInt("Сколько пар (key, value) добавить: ")
	for i := 0; i < n; i++ {
		k := readLine("Введите ключ (строка): ")
		v := readInt("Введите значение (число): ")
		h.Insert(k, v)
	}
	fmt.Printf("Размер: %d\n", h.Size())

	path, isText := pickFormat()
	reportSave("Хеш-таблица", path, save(h, path, isText))

	loaded := structures.NewHashTable(10)
	reportLoad("Хеш-таблица", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
}

func demoAVL() {
	t := structures.NewAVLTree()
	n := readInt("Сколько элементов добавить в AVL: ")
	for i := 0; i < n; i++ {
		t.Insert(readInt("Введите значение: "))
	}
	fmt.Printf("Размер: %d\n", t.Size())
	fmt.Print("Элементы (по возрастанию): ")
	for _, v := range t.Inorder() {
		fmt.Printf("%d ", v)
	}
	fmt.Println()

	path, isText := pickFormat()
	reportSave("AVL-дерево", path, save(t, path, isText))

	loaded := structures.NewAVLTree()
	reportLoad("AVL-дерево", load(loaded, path, isText))
	fmt.Printf("Размер загруженной структуры: %d\n", loaded.Size())
	fmt.Print("Элементы загруженной структуры: ")
	for _, v := range loaded.Inorder() {
		fmt.Printf("%d ", v)
	}
	fmt.Println()
}

func main() {
	for {
		fmt.Println("\nСтруктуры данных:")
		fmt.Println("1. Массив")
		fmt.Println("2. Односвязный список")
		fmt.Println("3. Двусвязный список")
		fmt.Println("4. Стек")
		fmt.Println("5. Очередь")
		fmt.Println("6. Хэш-таблица")
		fmt.Println("7. АВЛ дерево")
		fmt.Println("0. Выход")
		choice := readInt("Выбор: ")
		switch choice {
		case 0:
			return
		case 1:
			demoArray()
		case 2:
			demoSinglyList()
		case 3:
			demoDoublyList()
		case 4:
			demoStack()
		case 5:
			demoQueue()
		case 6:
			demoHashTable()
		case 7:
			demoAVL()
		default:
			fmt.Println("Нет такого пункта")
		}
	}
}