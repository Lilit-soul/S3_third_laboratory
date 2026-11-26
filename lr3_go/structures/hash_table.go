package structures

import (
	"bytes"
	"encoding/gob"
	"encoding/json"
	"os"
)

type HNode struct {
	Key   string
	Value int
	Next  *HNode
}

type HashTable struct {
	table []*HNode
	size  int
	count int
}

func NewHashTable(size int) *HashTable {
	if size <= 0 {
		size = 1
	}
	return &HashTable{table: make([]*HNode, size), size: size}
}

func (h *HashTable) hash(key string) int {
	sum := 0
	for _, c := range key {
		sum += int(c)
	}
	return sum % h.size
}

func (h *HashTable) Insert(key string, value int) {
	idx := h.hash(key)
	for curr := h.table[idx]; curr != nil; curr = curr.Next {
		if curr.Key == key {
			curr.Value = value
			return
		}
	}
	h.table[idx] = &HNode{Key: key, Value: value, Next: h.table[idx]}
	h.count++
}

func (h *HashTable) Get(key string) (int, bool) {
	idx := h.hash(key)
	for curr := h.table[idx]; curr != nil; curr = curr.Next {
		if curr.Key == key {
			return curr.Value, true
		}
	}
	return 0, false
}

func (h *HashTable) Remove(key string) bool {
	idx := h.hash(key)
	curr := h.table[idx]
	var prev *HNode
	for curr != nil {
		if curr.Key == key {
			if prev != nil {
				prev.Next = curr.Next
			} else {
				h.table[idx] = curr.Next
			}
			h.count--
			return true
		}
		prev = curr
		curr = curr.Next
	}
	return false
}

func (h *HashTable) Contains(key string) bool {
	_, found := h.Get(key)
	return found
}

func (h *HashTable) Size() int { return h.count }
func (h *HashTable) Clear() {
	h.table = make([]*HNode, h.size)
	h.count = 0
}

// Сериализация
type kvPair struct {
	Key   string `json:"key"`
	Value int    `json:"value"`
}

func (h *HashTable) pairs() []kvPair {
	out := make([]kvPair, 0, h.count)
	for _, bucket := range h.table {
		for curr := bucket; curr != nil; curr = curr.Next {
			out = append(out, kvPair{Key: curr.Key, Value: curr.Value})
		}
	}
	return out
}

func (h *HashTable) fromPairs(ps []kvPair) {
	h.Clear()
	for _, p := range ps {
		h.Insert(p.Key, p.Value)
	}
}

func (h *HashTable) GobEncode() ([]byte, error) {
	var buf bytes.Buffer
	if err := gob.NewEncoder(&buf).Encode(h.pairs()); err != nil {
		return nil, err
	}
	return buf.Bytes(), nil
}

func (h *HashTable) GobDecode(data []byte) error {
	var ps []kvPair
	if err := gob.NewDecoder(bytes.NewReader(data)).Decode(&ps); err != nil {
		return err
	}
	h.fromPairs(ps)
	return nil
}

func (h *HashTable) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(h)
}

func (h *HashTable) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(h)
}

func (h *HashTable) SaveText(path string) error {
	data, err := json.MarshalIndent(h.pairs(), "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (h *HashTable) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	var ps []kvPair
	if err := json.Unmarshal(data, &ps); err != nil {
		return err
	}
	h.fromPairs(ps)
	return nil
}
