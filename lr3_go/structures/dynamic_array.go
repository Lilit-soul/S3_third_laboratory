package structures

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type DynamicArray struct {
	data []string
}

func NewDynamicArray() *DynamicArray {
	return &DynamicArray{data: make([]string, 0)}
}

func (a *DynamicArray) PushBack(val string) { a.data = append(a.data, val) }

func (a *DynamicArray) Insert(index int, val string) error {
	if index < 0 || index > len(a.data) {
		return errors.New("index out of range")
	}
	a.data = append(a.data, "")
	copy(a.data[index+1:], a.data[index:])
	a.data[index] = val
	return nil
}

func (a *DynamicArray) PopBack() error {
	if len(a.data) == 0 {
		return errors.New("pop_back on empty")
	}
	a.data = a.data[:len(a.data)-1]
	return nil
}

func (a *DynamicArray) Contains(value string) bool {
	for i := 0; i < a.Size(); i++ {
		v, err := a.Get(i)
		if err == nil && v == value {
			return true
		}
	}
	return false
}

func (a *DynamicArray) Remove(value string) bool {
	for i := 0; i < a.Size(); i++ {
		v, err := a.Get(i)
		if err == nil && v == value {
			if removeErr := a.RemoveAt(i); removeErr != nil {
				return false
			}
			return true
		}
	}
	return false
}
func (a *DynamicArray) RemoveAt(index int) error {
	if index < 0 || index >= len(a.data) {
		return errors.New("index out of range")
	}
	a.data = append(a.data[:index], a.data[index+1:]...)
	return nil
}

func (a *DynamicArray) Get(index int) (string, error) {
	if index < 0 || index >= len(a.data) {
		return "", errors.New("index out of range")
	}
	return a.data[index], nil
}

func (a *DynamicArray) Size() int   { return len(a.data) }
func (a *DynamicArray) Empty() bool { return len(a.data) == 0 }
func (a *DynamicArray) Clear()      { a.data = nil }

// Сериализация
func (a *DynamicArray) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(a.data)
}

func (a *DynamicArray) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(&a.data)
}

func (a *DynamicArray) SaveText(path string) error {
	data, err := json.MarshalIndent(a.data, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (a *DynamicArray) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	return json.Unmarshal(data, &a.data)
}
