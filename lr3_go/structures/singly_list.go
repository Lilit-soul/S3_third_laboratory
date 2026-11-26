package structures

import (
	"bytes"
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type SNode struct {
	Value string
	Next  *SNode
}

type SinglyList struct {
	head *SNode
	size int
}

func NewSinglyList() *SinglyList { return &SinglyList{} }

func (l *SinglyList) PushFront(val string) {
	l.head = &SNode{Value: val, Next: l.head}
	l.size++
}

func (l *SinglyList) PushBack(val string) {
	newNode := &SNode{Value: val}
	if l.head == nil {
		l.head = newNode
	} else {
		curr := l.head
		for curr.Next != nil {
			curr = curr.Next
		}
		curr.Next = newNode
	}
	l.size++
}

func (l *SinglyList) PopFront() (string, error) {
	if l.head == nil {
		return "", errors.New("list is empty")
	}
	val := l.head.Value
	l.head = l.head.Next
	l.size--
	return val, nil
}

func (l *SinglyList) Remove(val string) bool {
	if l.head == nil {
		return false
	}
	if l.head.Value == val {
		l.head = l.head.Next
		l.size--
		return true
	}
	curr := l.head
	for curr.Next != nil {
		if curr.Next.Value == val {
			curr.Next = curr.Next.Next
			l.size--
			return true
		}
		curr = curr.Next
	}
	return false
}

func (l *SinglyList) InsertAfter(target, val string) error {
	curr := l.head
	for curr != nil && curr.Value != target {
		curr = curr.Next
	}
	if curr == nil {
		return errors.New("target not found")
	}
	curr.Next = &SNode{Value: val, Next: curr.Next}
	l.size++
	return nil
}

func (l *SinglyList) InsertBefore(target, val string) error {
	if l.head == nil {
		return errors.New("list is empty")
	}
	if l.head.Value == target {
		l.PushFront(val)
		return nil
	}
	curr := l.head
	for curr.Next != nil && curr.Next.Value != target {
		curr = curr.Next
	}
	if curr.Next == nil {
		return errors.New("target not found")
	}
	curr.Next = &SNode{Value: val, Next: curr.Next}
	l.size++
	return nil
}

func (l *SinglyList) PopBack() (string, error) {
	if l.head == nil {
		return "", errors.New("list is empty")
	}
	if l.head.Next == nil {
		val := l.head.Value
		l.head = nil
		l.size--
		return val, nil
	}
	curr := l.head
	for curr.Next.Next != nil {
		curr = curr.Next
	}
	val := curr.Next.Value
	curr.Next = nil
	l.size--
	return val, nil
}

func (l *SinglyList) RemoveAfter(target string) bool {
	curr := l.head
	for curr != nil && curr.Value != target {
		curr = curr.Next
	}
	if curr == nil || curr.Next == nil {
		return false
	}
	curr.Next = curr.Next.Next
	l.size--
	return true
}

func (l *SinglyList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", errors.New("index out of range")
	}
	curr := l.head
	for i := 0; i < index; i++ {
		curr = curr.Next
	}
	return curr.Value, nil
}

func (l *SinglyList) Contains(val string) bool {
	for curr := l.head; curr != nil; curr = curr.Next {
		if curr.Value == val {
			return true
		}
	}
	return false
}

func (l *SinglyList) Size() int   { return l.size }
func (l *SinglyList) Empty() bool { return l.size == 0 }
func (l *SinglyList) Clear()      { l.head = nil; l.size = 0 }

// Сериализация
func (l *SinglyList) ToSlice() []string {
	out := make([]string, 0, l.size)
	for curr := l.head; curr != nil; curr = curr.Next {
		out = append(out, curr.Value)
	}
	return out
}

func (l *SinglyList) fromSlice(vals []string) {
	l.Clear()
	for _, v := range vals {
		l.PushBack(v)
	}
}

func (l *SinglyList) GobEncode() ([]byte, error) {
	var buf bytes.Buffer
	if err := gob.NewEncoder(&buf).Encode(l.ToSlice()); err != nil {
		return nil, err
	}
	return buf.Bytes(), nil
}

func (l *SinglyList) GobDecode(data []byte) error {
	var vals []string
	if err := gob.NewDecoder(bytes.NewReader(data)).Decode(&vals); err != nil {
		return err
	}
	l.fromSlice(vals)
	return nil
}

func (l *SinglyList) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(l)
}

func (l *SinglyList) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(l)
}

func (l *SinglyList) SaveText(path string) error {
	data, err := json.MarshalIndent(l.ToSlice(), "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (l *SinglyList) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	var vals []string
	if err := json.Unmarshal(data, &vals); err != nil {
		return err
	}
	l.fromSlice(vals)
	return nil
}
