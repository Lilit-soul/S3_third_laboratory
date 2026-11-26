package structures

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type Stack struct {
	data []string
}

func NewStack() *Stack { return &Stack{data: make([]string, 0)} }

func (s *Stack) Push(val string) { s.data = append(s.data, val) }

func (s *Stack) Pop() (string, error) {
	if len(s.data) == 0 {
		return "", errors.New("stack is empty")
	}
	val := s.data[len(s.data)-1]
	s.data = s.data[:len(s.data)-1]
	return val, nil
}

func (s *Stack) Top() (string, error) {
	if len(s.data) == 0 {
		return "", errors.New("stack is empty")
	}
	return s.data[len(s.data)-1], nil
}

func (s *Stack) Size() int   { return len(s.data) }
func (s *Stack) Empty() bool { return len(s.data) == 0 }
func (s *Stack) Clear()      { s.data = nil }

// Сериализация
func (s *Stack) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(s.data)
}

func (s *Stack) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(&s.data)
}

func (s *Stack) SaveText(path string) error {
	data, err := json.MarshalIndent(s.data, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (s *Stack) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	return json.Unmarshal(data, &s.data)
}
