package structures

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type Queue struct {
	data []string
}

func NewQueue() *Queue { return &Queue{data: make([]string, 0)} }

func (q *Queue) Push(val string) { q.data = append(q.data, val) }

func (q *Queue) Pop() (string, error) {
	if len(q.data) == 0 {
		return "", errors.New("queue is empty")
	}
	val := q.data[0]
	q.data = q.data[1:]
	return val, nil
}

func (q *Queue) Front() (string, error) {
	if len(q.data) == 0 {
		return "", errors.New("queue is empty")
	}
	return q.data[0], nil
}

func (q *Queue) Size() int   { return len(q.data) }
func (q *Queue) Empty() bool { return len(q.data) == 0 }
func (q *Queue) Clear()      { q.data = nil }

// Сериализация
func (q *Queue) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(q.data)
}

func (q *Queue) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(&q.data)
}

func (q *Queue) SaveText(path string) error {
	data, err := json.MarshalIndent(q.data, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (q *Queue) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	return json.Unmarshal(data, &q.data)
}
