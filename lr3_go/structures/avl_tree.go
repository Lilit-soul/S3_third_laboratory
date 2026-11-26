package structures

import (
	"bytes"
	"encoding/gob"
	"encoding/json"
	"errors"
	"os"
)

type AVLNode struct {
	Value  int
	Left   *AVLNode
	Right  *AVLNode
	Height int
}

type AVLTree struct {
	root *AVLNode
	size int
}

func NewAVLTree() *AVLTree { return &AVLTree{} }

func height(n *AVLNode) int {
	if n == nil {
		return 0
	}
	return n.Height
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func updateHeight(n *AVLNode) { n.Height = 1 + max(height(n.Left), height(n.Right)) }

func balanceFactor(n *AVLNode) int {
	if n == nil {
		return 0
	}
	return height(n.Left) - height(n.Right)
}

func rotateRight(y *AVLNode) *AVLNode {
	x := y.Left
	T2 := x.Right
	x.Right = y
	y.Left = T2
	updateHeight(y)
	updateHeight(x)
	return x
}

func rotateLeft(x *AVLNode) *AVLNode {
	y := x.Right
	T2 := y.Left
	y.Left = x
	x.Right = T2
	updateHeight(x)
	updateHeight(y)
	return y
}

func balance(n *AVLNode) *AVLNode {
	updateHeight(n)
	bf := balanceFactor(n)
	if bf > 1 {
		if balanceFactor(n.Left) < 0 {
			n.Left = rotateLeft(n.Left)
		}
		return rotateRight(n)
	}
	if bf < -1 {
		if balanceFactor(n.Right) > 0 {
			n.Right = rotateRight(n.Right)
		}
		return rotateLeft(n)
	}
	return n
}

func insert(n *AVLNode, val int) (*AVLNode, bool) {
	if n == nil {
		return &AVLNode{Value: val, Height: 1}, true
	}
	inserted := false
	if val < n.Value {
		n.Left, inserted = insert(n.Left, val)
	} else if val > n.Value {
		n.Right, inserted = insert(n.Right, val)
	} else {
		return n, false
	}
	return balance(n), inserted
}

func (t *AVLTree) Insert(val int) {
	var inserted bool
	t.root, inserted = insert(t.root, val)
	if inserted {
		t.size++
	}
}

func findMin(n *AVLNode) *AVLNode {
	for n.Left != nil {
		n = n.Left
	}
	return n
}

func remove(n *AVLNode, val int) (*AVLNode, bool) {
	if n == nil {
		return nil, false
	}
	removed := false
	if val < n.Value {
		n.Left, removed = remove(n.Left, val)
	} else if val > n.Value {
		n.Right, removed = remove(n.Right, val)
	} else {
		if n.Left == nil || n.Right == nil {
			var child *AVLNode
			if n.Left != nil {
				child = n.Left
			} else {
				child = n.Right
			}
			return child, true
		}
		minNode := findMin(n.Right)
		n.Value = minNode.Value
		n.Right, _ = remove(n.Right, minNode.Value)
		removed = true
	}
	return balance(n), removed
}

func (t *AVLTree) Remove(val int) {
	var removed bool
	t.root, removed = remove(t.root, val)
	if removed {
		t.size--
	}
}

func contains(n *AVLNode, val int) bool {
	if n == nil {
		return false
	}
	if val == n.Value {
		return true
	}
	if val < n.Value {
		return contains(n.Left, val)
	}
	return contains(n.Right, val)
}

func (t *AVLTree) Contains(val int) bool { return contains(t.root, val) }
func (t *AVLTree) Size() int             { return t.size }
func (t *AVLTree) Empty() bool           { return t.size == 0 }
func (t *AVLTree) Clear()                { t.root = nil; t.size = 0 }

func (t *AVLTree) Inorder() []int {
	var res []int
	var traverse func(*AVLNode)
	traverse = func(n *AVLNode) {
		if n == nil {
			return
		}
		traverse(n.Left)
		res = append(res, n.Value)
		traverse(n.Right)
	}
	traverse(t.root)
	return res
}

func (t *AVLTree) Min() (int, error) {
	if t.root == nil {
		return 0, errors.New("tree is empty")
	}
	curr := t.root
	for curr.Left != nil {
		curr = curr.Left
	}
	return curr.Value, nil
}

// Сериализация
func (t *AVLTree) ToSlice() []int {
	return t.Inorder()
}

func (t *AVLTree) fromSlice(vals []int) {
	t.Clear()
	for _, v := range vals {
		t.Insert(v)
	}
}

func (t *AVLTree) GobEncode() ([]byte, error) {
	var buf bytes.Buffer
	if err := gob.NewEncoder(&buf).Encode(t.ToSlice()); err != nil {
		return nil, err
	}
	return buf.Bytes(), nil
}

func (t *AVLTree) GobDecode(data []byte) error {
	var vals []int
	if err := gob.NewDecoder(bytes.NewReader(data)).Decode(&vals); err != nil {
		return err
	}
	t.fromSlice(vals)
	return nil
}

func (t *AVLTree) SaveBinary(path string) error {
	f, err := os.Create(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewEncoder(f).Encode(t)
}

func (t *AVLTree) LoadBinary(path string) error {
	f, err := os.Open(path)
	if err != nil {
		return err
	}
	defer f.Close()
	return gob.NewDecoder(f).Decode(t)
}

func (t *AVLTree) SaveText(path string) error {
	data, err := json.MarshalIndent(t.ToSlice(), "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(path, data, 0644)
}

func (t *AVLTree) LoadText(path string) error {
	data, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	var vals []int
	if err := json.Unmarshal(data, &vals); err != nil {
		return err
	}
	t.fromSlice(vals)
	return nil
}
