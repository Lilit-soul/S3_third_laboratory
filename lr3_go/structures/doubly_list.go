package structures

import (
	"bytes"
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type DNode struct {
	Value string
	Prev  *DNode
	Next  *DNode
}

type DoublyList struct {
	head *DNode
	tail *DNode
	size int
}

func NewDoublyList() *DoublyList { return &DoublyList{} }

func (l *DoublyList) PushFront(val string) {
	newNode := &DNode{Value: val, Next: l.head}
	if l.head != nil {
		l.head.Prev = newNode
	} else {
		l.tail = newNode
	}
	l.head = newNode
	l.size++
}

func (l *DoublyList) PushBack(val string) {
	newNode := &DNode{Value: val, Prev: l.tail}
	if l.tail != nil {
		l.tail.Next = newNode
	} else {
		l.head = newNode
	}
	l.tail = newNode
	l.size++
}

func (l *DoublyList) PopFront() (string, error) {
	if l.head == nil {
		return "", errors.New("list is empty")
	}
	val := l.head.Value
	l.head = l.head.Next
	if l.head != nil {
		l.head.Prev = nil
	} else {
		l.tail = nil
	}
	l.size--
	return val, nil
}

func (l *DoublyList) PopBack() (string, error) {
	if l.tail == nil {
		return "", errors.New("list is empty")
	}
	val := l.tail.Value
	l.tail = l.tail.Prev
	if l.tail != nil {
		l.tail.Next = nil
	} else {
		l.head = nil
	}
	l.size--
	return val, nil
}

func (l *DoublyList) InsertAfter(target, val string) error {
	curr := l.head
	for curr != nil && curr.Value != target {
		curr = curr.Next
	}
	if curr == nil {
		return errors.New("target not found")
	}
	newNode := &DNode{Value: val, Prev: curr, Next: curr.Next}
	if curr.Next != nil {
		curr.Next.Prev = newNode
	} else {
		l.tail = newNode
	}
	curr.Next = newNode
	l.size++
	return nil
}

func (l *DoublyList) InsertBefore(target, val string) error {
	curr := l.head
	for curr != nil && curr.Value != target {
		curr = curr.Next
	}
	if curr == nil {
		return errors.New("target not found")
	}
	newNode := &DNode{Value: val, Next: curr, Prev: curr.Prev}
	if curr.Prev != nil {
		curr.Prev.Next = newNode
	} else {
		l.head = newNode
	}
	curr.Prev = newNode
	l.size++
	return nil
}

func (l *DoublyList) Remove(val string) bool {
	curr := l.head
	for curr != nil && curr.Value != val {
		curr = curr.Next
	}
	if curr == nil {
		return false
	}
	if curr.Prev != nil {
		curr.Prev.Next = curr.Next
	} else {
		l.head = curr.Next
	}
	if curr.Next != nil {
		curr.Next.Prev = curr.Prev
	} else {
		l.tail = curr.Prev
	}
	l.size--
	return true
}

func (l *DoublyList) RemoveAfter(target string) bool {
	curr := l.head
	for curr != nil && curr.Value != target {
		curr = curr.Next
	}
	if curr == nil || curr.Next == nil {
		return false
	}
	toDel := curr.Next
	curr.Next = toDel.Next
	if toDel.Next != nil {
		toDel.Next.Prev = curr
	} else {
		l.tail = curr
	}
	l.size--
	return true
}

func (l *DoublyList) At(index int) (string, error) {
	if index < 0 || index >= l.size {
		return "", errors.New("index out of range")
	}
	curr := l.head
	for i := 0; i < index; i++ {
		curr = curr.Next
	}
	return curr.Value, nil
}

func (l *DoublyList) Contains(val string) bool {
	for curr := l.head; curr != nil; curr = curr.Next {
		if curr.Value == val {
			return true
		}
	}
	return false
}

func (l *DoublyList) Size() int   { return l.size }
func (l *DoublyList) Empty() bool { return l.size == 0 }
func (l *DoublyList) Clear()      { l.head = nil; l.tail = nil; l.size = 0 }

// Сериализация
func (l *DoublyList) ToSlice() []string {
	out := make([]string, 0, l.size)
	for curr := l.head; curr != nil; curr = curr.Next {
		out = append(out, curr.Value)
	}
	return out
}

func (l *DoublyList) fromSlice(vals []string) {
	l.Clear()
	for _, v := range vals {
		l.PushBack(v)
	}
}

func (l *DoublyList) GobEncode() ([]byte, error) {
	var buf bytes.Buffer
	if err := gob.NewEncoder(&buf).Encode(l.ToSlice()); err != nil {
		return nil, err
	}
	return buf.Bytes(), nil
}

func (l *DoublyList) GobDecode(data []byte) error {
	var vals []string
	if err := gob.NewDecoder(bytes.NewReader(data)).Decode(&vals); err != nil {
		return err
	}
	l.fromSlice(vals)
	return nil
}

func (l *DoublyList) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(l)
}

func (l *DoublyList) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(l)
}

func (l *DoublyList) SaveText(path string) error {
	data, err := json.MarshalIndent(l.ToSlice(), "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (l *DoublyList) LoadText(path string) error {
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
