package tests

import (
	"fmt"
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
	"lr3_go/structures"
)

// Массив
func TestDynamicArray_PushPop(t *testing.T) {
	a := structures.NewDynamicArray()

	a.PushBack("A")
	a.PushBack("B")

	assert.Equal(t, 2, a.Size())

	val, err := a.Get(0)
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	val, err = a.Get(1)
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	err = a.PopBack()
	require.NoError(t, err)
	assert.Equal(t, 1, a.Size())

	val, err = a.Get(0)
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	err = a.PopBack()
	require.NoError(t, err)
	assert.True(t, a.Empty())

	err = a.PopBack()
	assert.Error(t, err)
}

func TestDynamicArray_InsertRemove(t *testing.T) {
	a := structures.NewDynamicArray()
	a.PushBack("A")
	a.PushBack("C")

	err := a.Insert(1, "B")
	require.NoError(t, err)

	val, err := a.Get(1)
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	assert.Equal(t, 3, a.Size())

	err = a.RemoveAt(1)
	require.NoError(t, err)
	assert.Equal(t, 2, a.Size())

	val, err = a.Get(1)
	require.NoError(t, err)
	assert.Equal(t, "C", val)

	err = a.RemoveAt(10)
	assert.Error(t, err)
}

func TestDynamicArray_ContainsAndRemoveValue(t *testing.T) {
	a := structures.NewDynamicArray()
	a.PushBack("A")
	a.PushBack("B")
	a.PushBack("A")

	assert.True(t, a.Contains("A"))
	assert.False(t, a.Contains("C"))

	assert.True(t, a.Remove("A"))
	assert.Equal(t, 2, a.Size())
	assert.True(t, a.Contains("A"))

	assert.False(t, a.Remove("C"))
}

func TestDynamicArray_EmptyOperations(t *testing.T) {
	a := structures.NewDynamicArray()

	assert.True(t, a.Empty())

	_, err := a.Get(0)
	assert.Error(t, err)

	err = a.RemoveAt(0)
	assert.Error(t, err)

	err = a.Insert(0, "A")
	require.NoError(t, err)
}

func TestDynamicArray_InsertAtEdges(t *testing.T) {
	a := structures.NewDynamicArray()

	require.NoError(t, a.Insert(0, "A"))
	assert.Equal(t, 1, a.Size())

	require.NoError(t, a.Insert(0, "B"))
	val, _ := a.Get(0)
	assert.Equal(t, "B", val)

	require.NoError(t, a.Insert(2, "C"))
	val, _ = a.Get(2)
	assert.Equal(t, "C", val)

	err := a.Insert(10, "X")
	assert.Error(t, err)
}

func TestDynamicArray_RemoveAllCases(t *testing.T) {
	a := structures.NewDynamicArray()
	a.PushBack("A")
	a.PushBack("B")
	a.PushBack("A")
	a.PushBack("C")

	assert.True(t, a.Remove("A"))
	assert.Equal(t, 3, a.Size())

	assert.True(t, a.Contains("A"))

	assert.False(t, a.Remove("Z"))
}

func TestHashTable_ZeroCapacity(t *testing.T) {
	h := structures.NewHashTable(0)
	assert.NotNil(t, h)

	h.Insert("k", 1)
	val, ok := h.Get("k")
	assert.True(t, ok)
	assert.Equal(t, 1, val)
}

func TestDynamicArray_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	a := structures.NewDynamicArray()
	require.NoError(t, a.SaveBinary(filename))

	a2 := structures.NewDynamicArray()
	require.NoError(t, a2.LoadBinary(filename))
	assert.True(t, a2.Empty())
}

func TestDynamicArray_Clear(t *testing.T) {
	a := structures.NewDynamicArray()
	a.PushBack("A")
	a.PushBack("B")
	a.Clear()

	assert.True(t, a.Empty())
	assert.Equal(t, 0, a.Size())
}

func TestDynamicArray_Serialization(t *testing.T) {
	filename := "test_array.bin"
	defer os.Remove(filename)

	a := structures.NewDynamicArray()
	a.PushBack("1")
	a.PushBack("2")
	a.PushBack("3")

	err := a.SaveBinary(filename)
	require.NoError(t, err)

	a2 := structures.NewDynamicArray()
	err = a2.LoadBinary(filename)
	require.NoError(t, err)

	assert.Equal(t, 3, a2.Size())

	val, err := a2.Get(0)
	require.NoError(t, err)
	assert.Equal(t, "1", val)

	val, err = a2.Get(1)
	require.NoError(t, err)
	assert.Equal(t, "2", val)

	val, err = a2.Get(2)
	require.NoError(t, err)
	assert.Equal(t, "3", val)
}

func TestDynamicArray_TextSerialization(t *testing.T) {
	filename := "test_array.txt"
	defer os.Remove(filename)

	a := structures.NewDynamicArray()
	a.PushBack("1")
	a.PushBack("2")
	a.PushBack("3")

	require.NoError(t, a.SaveText(filename))

	a2 := structures.NewDynamicArray()
	require.NoError(t, a2.LoadText(filename))

	assert.Equal(t, 3, a2.Size())
	val, _ := a2.Get(0)
	assert.Equal(t, "1", val)
}

func TestDynamicArray_LoadNonExistent(t *testing.T) {
	a := structures.NewDynamicArray()
	err := a.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = a.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

// Односвязный массив
func TestSinglyList_PushPop(t *testing.T) {
	l := structures.NewSinglyList()

	l.PushBack("A")
	assert.Equal(t, 1, l.Size())
	val, err := l.At(0)
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	l.PushFront("B")
	assert.Equal(t, 2, l.Size())
	val, err = l.At(0)
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	popped, err := l.PopFront()
	require.NoError(t, err)
	assert.Equal(t, "B", popped)
	assert.Equal(t, 1, l.Size())

	l.PopFront()
	_, err = l.PopFront()
	assert.Error(t, err)
}

func TestSinglyList_PopBack(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	val, err := l.PopBack()
	require.NoError(t, err)
	assert.Equal(t, "C", val)
	assert.Equal(t, 2, l.Size())

	val, err = l.PopBack()
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	val, err = l.PopBack()
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	assert.True(t, l.Empty())

	_, err = l.PopBack()
	assert.Error(t, err)
}

func TestSinglyList_InsertRemove(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("C")

	err := l.InsertAfter("A", "B")
	require.NoError(t, err)
	assert.Equal(t, 3, l.Size())

	val, err := l.At(1)
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	err = l.InsertAfter("Z", "X")
	assert.Error(t, err)

	assert.True(t, l.RemoveAfter("A"))
	assert.Equal(t, 2, l.Size())

	val, err = l.At(1)
	require.NoError(t, err)
	assert.Equal(t, "C", val)

	assert.False(t, l.RemoveAfter("C"))
	assert.False(t, l.RemoveAfter("Z"))
}

func TestSinglyList_Access(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("X")
	l.PushBack("Y")

	val, err := l.At(0)
	require.NoError(t, err)
	assert.Equal(t, "X", val)

	val, err = l.At(1)
	require.NoError(t, err)
	assert.Equal(t, "Y", val)

	_, err = l.At(5)
	assert.Error(t, err)
}

func TestSinglyList_InsertBeforeAllBranches(t *testing.T) {
	l := structures.NewSinglyList()

	err := l.InsertBefore("A", "X")
	assert.Error(t, err)

	l.PushBack("B")
	l.PushBack("C")
	l.PushBack("D")

	err = l.InsertBefore("B", "A")
	require.NoError(t, err)
	assert.Equal(t, 4, l.Size())
	val, _ := l.At(0)
	assert.Equal(t, "A", val)

	err = l.InsertBefore("C", "X")
	require.NoError(t, err)
	assert.Equal(t, 5, l.Size())
	val, _ = l.At(2)
	assert.Equal(t, "X", val)

	err = l.InsertBefore("Z", "W")
	assert.Error(t, err)
	assert.Equal(t, 5, l.Size())
}

func TestSinglyList_RemoveAllBranches(t *testing.T) {
	l := structures.NewSinglyList()

	assert.False(t, l.Remove("A"))

	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")
	l.PushBack("D")
	l.PushBack("E")

	assert.True(t, l.Remove("A"))
	assert.Equal(t, 4, l.Size())
	val, _ := l.At(0)
	assert.Equal(t, "B", val)

	assert.True(t, l.Remove("C"))
	assert.Equal(t, 3, l.Size())
	assert.Equal(t, []string{"B", "D", "E"}, l.ToSlice())

	assert.True(t, l.Remove("E"))
	assert.Equal(t, 2, l.Size())
	assert.Equal(t, []string{"B", "D"}, l.ToSlice())

	assert.False(t, l.Remove("Z"))
	assert.Equal(t, 2, l.Size())
}

func TestSinglyList_RemoveAllCases(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	assert.True(t, l.Remove("A"))
	assert.Equal(t, 2, l.Size())
	val, _ := l.At(0)
	assert.Equal(t, "B", val)

	assert.True(t, l.Remove("B"))
	assert.Equal(t, 1, l.Size())
	val, _ = l.At(0)
	assert.Equal(t, "C", val)

	assert.True(t, l.Remove("C"))
	assert.Equal(t, 0, l.Size())
	assert.True(t, l.Empty())

	assert.False(t, l.Remove("Z"))
}

func TestSinglyList_EmptyOperations(t *testing.T) {
	l := structures.NewSinglyList()

	assert.True(t, l.Empty())
	assert.Equal(t, 0, l.Size())

	_, err := l.PopFront()
	assert.Error(t, err)

	_, err = l.PopBack()
	assert.Error(t, err)

	_, err = l.At(0)
	assert.Error(t, err)

	assert.False(t, l.Contains("A"))
	assert.False(t, l.Remove("A"))
}

func TestSinglyList_RemoveDuplicates(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("A")
	l.PushBack("C")
	l.PushBack("A")

	assert.True(t, l.Remove("A"))
	assert.Equal(t, 4, l.Size())
	val, _ := l.At(0)
	assert.Equal(t, "B", val)

	assert.True(t, l.Contains("A"))
}

func TestSinglyList_InsertBeforeAllPositions(t *testing.T) {
	l := structures.NewSinglyList()

	err := l.InsertBefore("A", "X")
	assert.Error(t, err)
	assert.Equal(t, 0, l.Size())

	l.PushBack("X")
	err = l.InsertBefore("X", "W")
	require.NoError(t, err)
	val, _ := l.At(0)
	assert.Equal(t, "W", val)

	l.PushBack("Y")
	l.PushBack("Z")
	err = l.InsertBefore("Y", "V")
	require.NoError(t, err)

	assert.Equal(t, 5, l.Size())
}

func TestSinglyList_Contains(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")

	assert.True(t, l.Contains("A"))
	assert.True(t, l.Contains("B"))
	assert.False(t, l.Contains("C"))
}

func TestSinglyList_Clear(t *testing.T) {
	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")
	l.Clear()

	assert.True(t, l.Empty())
	assert.Equal(t, 0, l.Size())
}

func TestSinglyList_Serialization(t *testing.T) {
	filename := "test_singly.bin"
	defer os.Remove(filename)

	l := structures.NewSinglyList()
	l.PushBack("1")
	l.PushBack("2")
	l.PushBack("3")

	err := l.SaveBinary(filename)
	require.NoError(t, err)

	l2 := structures.NewSinglyList()
	err = l2.LoadBinary(filename)
	require.NoError(t, err)

	assert.Equal(t, 3, l2.Size())

	val, err := l2.At(0)
	require.NoError(t, err)
	assert.Equal(t, "1", val)

	val, err = l2.At(2)
	require.NoError(t, err)
	assert.Equal(t, "3", val)
}

func TestSinglyList_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	l := structures.NewSinglyList()
	require.NoError(t, l.SaveBinary(filename))

	l2 := structures.NewSinglyList()
	require.NoError(t, l2.LoadBinary(filename))
	assert.True(t, l2.Empty())
}

func TestSinglyList_LoadNonExistent(t *testing.T) {
	l := structures.NewSinglyList()
	err := l.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = l.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

func TestSinglyList_TextSerialization(t *testing.T) {
	filename := "test_singly.txt"
	defer os.Remove(filename)

	l := structures.NewSinglyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	require.NoError(t, l.SaveText(filename))

	l2 := structures.NewSinglyList()
	require.NoError(t, l2.LoadText(filename))

	assert.Equal(t, 3, l2.Size())
	assert.Equal(t, []string{"A", "B", "C"}, l2.ToSlice())
}

// Двусвязный массив
func TestDoublyList_PushPop(t *testing.T) {
	l := structures.NewDoublyList()

	l.PushBack("A")
	l.PushFront("B")

	assert.Equal(t, 2, l.Size())
	assert.Equal(t, []string{"B", "A"}, l.ToSlice())

	val, err := l.PopBack()
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	val, err = l.PopFront()
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	assert.True(t, l.Empty())

	_, err = l.PopBack()
	assert.Error(t, err)
}

func TestDoublyList_PushFrontEmpty(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushFront("A")

	assert.Equal(t, 1, l.Size())
	val, _ := l.At(0)
	assert.Equal(t, "A", val)
}

func TestDoublyList_InsertBeforeHead(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("B")
	l.PushBack("C")

	err := l.InsertBefore("B", "A")
	require.NoError(t, err)

	assert.Equal(t, []string{"A", "B", "C"}, l.ToSlice())
}

func TestDoublyList_RemoveMiddleAndTail(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")
	l.PushBack("D")

	assert.True(t, l.Remove("B"))
	assert.Equal(t, []string{"A", "C", "D"}, l.ToSlice())

	assert.True(t, l.Remove("D"))
	assert.Equal(t, []string{"A", "C"}, l.ToSlice())

	assert.True(t, l.Remove("A"))
	assert.Equal(t, []string{"C"}, l.ToSlice())
}

func TestDoublyList_RemoveAfterAllCases(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	assert.True(t, l.RemoveAfter("A"))
	assert.Equal(t, []string{"A", "C"}, l.ToSlice())

	assert.False(t, l.RemoveAfter("C"))

	assert.False(t, l.RemoveAfter("Z"))
}

func TestDoublyList_InsertRemove(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("C")

	err := l.InsertBefore("C", "B")
	require.NoError(t, err)
	assert.Equal(t, []string{"A", "B", "C"}, l.ToSlice())

	assert.True(t, l.Remove("B"))
	assert.Equal(t, 2, l.Size())
	assert.False(t, l.Contains("B"))

	assert.False(t, l.Remove("Z"))
}

func TestDoublyList_RemoveAfter(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	assert.True(t, l.RemoveAfter("A"))
	assert.Equal(t, []string{"A", "C"}, l.ToSlice())

	assert.False(t, l.RemoveAfter("C"))
	assert.False(t, l.RemoveAfter("Z"))
}

func TestDoublyList_Access(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("X")
	l.PushBack("Y")
	l.PushBack("Z")

	val, err := l.At(0)
	require.NoError(t, err)
	assert.Equal(t, "X", val)

	val, err = l.At(1)
	require.NoError(t, err)
	assert.Equal(t, "Y", val)

	val, err = l.At(2)
	require.NoError(t, err)
	assert.Equal(t, "Z", val)

	_, err = l.At(10)
	assert.Error(t, err)
}

func TestDoublyList_Contains(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")

	assert.True(t, l.Contains("A"))
	assert.True(t, l.Contains("B"))
	assert.False(t, l.Contains("C"))
}

func TestDoublyList_EmptyOperations(t *testing.T) {
	l := structures.NewDoublyList()

	assert.True(t, l.Empty())

	_, err := l.PopFront()
	assert.Error(t, err)

	_, err = l.PopBack()
	assert.Error(t, err)

	_, err = l.At(0)
	assert.Error(t, err)

	assert.False(t, l.Contains("A"))
	assert.False(t, l.Remove("A"))
}

func TestDoublyList_InsertAfterAllCases(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")

	err := l.InsertAfter("A", "X")
	require.NoError(t, err)
	assert.Equal(t, []string{"A", "X", "B", "C"}, l.ToSlice())

	err = l.InsertAfter("C", "Y")
	require.NoError(t, err)
	assert.Equal(t, []string{"A", "X", "B", "C", "Y"}, l.ToSlice())

	val, _ := l.At(4)
	assert.Equal(t, "Y", val)

	err = l.InsertAfter("Z", "W")
	assert.Error(t, err)
	assert.Equal(t, 5, l.Size())
}

func TestDoublyList_Clear(t *testing.T) {
	l := structures.NewDoublyList()
	l.PushBack("A")
	l.PushBack("B")
	l.Clear()

	assert.True(t, l.Empty())
	assert.Equal(t, 0, l.Size())
}

func TestDoublyList_Serialization(t *testing.T) {
	filename := "test_doubly.bin"
	defer os.Remove(filename)

	l := structures.NewDoublyList()
	l.PushBack("X")
	l.PushBack("Y")
	l.PushBack("Z")

	err := l.SaveBinary(filename)
	require.NoError(t, err)

	l2 := structures.NewDoublyList()
	err = l2.LoadBinary(filename)
	require.NoError(t, err)

	assert.Equal(t, 3, l2.Size())
	assert.Equal(t, []string{"X", "Y", "Z"}, l2.ToSlice())
}

func TestDoublyList_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	l := structures.NewDoublyList()
	require.NoError(t, l.SaveBinary(filename))

	l2 := structures.NewDoublyList()
	require.NoError(t, l2.LoadBinary(filename))
	assert.True(t, l2.Empty())
}

func TestDoublyList_TextSerialization(t *testing.T) {
	filename := "test_doubly.txt"
	defer os.Remove(filename)

	l := structures.NewDoublyList()
	l.PushBack("X")
	l.PushBack("Y")

	require.NoError(t, l.SaveText(filename))

	l2 := structures.NewDoublyList()
	require.NoError(t, l2.LoadText(filename))

	assert.Equal(t, 2, l2.Size())
	assert.Equal(t, []string{"X", "Y"}, l2.ToSlice())
}

func TestDoublyList_LoadNonExistent(t *testing.T) {
	l := structures.NewDoublyList()
	err := l.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = l.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

// Очередь
func TestQueue_PushPop(t *testing.T) {
	q := structures.NewQueue()

	q.Push("A")
	q.Push("B")

	assert.Equal(t, 2, q.Size())

	val, err := q.Front()
	require.NoError(t, err)
	assert.Equal(t, "A", val)

	popped, err := q.Pop()
	require.NoError(t, err)
	assert.Equal(t, "A", popped)
	assert.Equal(t, 1, q.Size())

	val, err = q.Front()
	require.NoError(t, err)
	assert.Equal(t, "B", val)

	q.Pop()

	_, err = q.Pop()
	assert.Error(t, err)

	_, err = q.Front()
	assert.Error(t, err)
}

func TestQueue_FIFO(t *testing.T) {
	q := structures.NewQueue()
	q.Push("1")
	q.Push("2")
	q.Push("3")

	val, _ := q.Pop()
	assert.Equal(t, "1", val)
	val, _ = q.Pop()
	assert.Equal(t, "2", val)
	val, _ = q.Pop()
	assert.Equal(t, "3", val)
}

func TestQueue_Clear(t *testing.T) {
	q := structures.NewQueue()
	q.Push("A")
	q.Push("B")
	q.Clear()

	assert.True(t, q.Empty())
	assert.Equal(t, 0, q.Size())
}

func TestQueue_EmptyOperations(t *testing.T) {
	q := structures.NewQueue()

	assert.True(t, q.Empty())

	_, err := q.Pop()
	assert.Error(t, err)

	_, err = q.Front()
	assert.Error(t, err)
}

func TestQueue_Serialization(t *testing.T) {
	filename := "test_queue.bin"
	defer os.Remove(filename)

	q := structures.NewQueue()
	q.Push("A")
	q.Push("B")
	q.Push("C")

	require.NoError(t, q.SaveBinary(filename))

	q2 := structures.NewQueue()
	require.NoError(t, q2.LoadBinary(filename))

	assert.Equal(t, 3, q2.Size())

	val, _ := q2.Pop()
	assert.Equal(t, "A", val)
	val, _ = q2.Pop()
	assert.Equal(t, "B", val)
	val, _ = q2.Pop()
	assert.Equal(t, "C", val)
}

func TestQueue_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	q := structures.NewQueue()
	require.NoError(t, q.SaveBinary(filename))

	q2 := structures.NewQueue()
	require.NoError(t, q2.LoadBinary(filename))
	assert.True(t, q2.Empty())
}

func TestQueue_TextSerialization(t *testing.T) {
	filename := "test_queue.txt"
	defer os.Remove(filename)

	q := structures.NewQueue()
	q.Push("A")
	q.Push("B")

	require.NoError(t, q.SaveText(filename))

	q2 := structures.NewQueue()
	require.NoError(t, q2.LoadText(filename))

	assert.Equal(t, 2, q2.Size())
}

func TestQueue_LoadNonExistent(t *testing.T) {
	q := structures.NewQueue()
	err := q.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = q.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

// Стек
func TestStack_PushPop(t *testing.T) {
	s := structures.NewStack()

	s.Push("A")
	s.Push("B")

	assert.Equal(t, 2, s.Size())

	val, err := s.Pop()
	require.NoError(t, err)
	assert.Equal(t, "B", val)
	assert.Equal(t, 1, s.Size())

	val, err = s.Pop()
	require.NoError(t, err)
	assert.Equal(t, "A", val)
	assert.True(t, s.Empty())

	_, err = s.Pop()
	assert.Error(t, err)
}

func TestStack_Top(t *testing.T) {
	s := structures.NewStack()
	s.Push("X")
	s.Push("Y")

	val, err := s.Top()
	require.NoError(t, err)
	assert.Equal(t, "Y", val)
	assert.Equal(t, 2, s.Size())

	s.Clear()
	_, err = s.Top()
	assert.Error(t, err)
}

func TestStack_LIFO(t *testing.T) {
	s := structures.NewStack()
	s.Push("1")
	s.Push("2")
	s.Push("3")

	val, _ := s.Pop()
	assert.Equal(t, "3", val)
	val, _ = s.Pop()
	assert.Equal(t, "2", val)
	val, _ = s.Pop()
	assert.Equal(t, "1", val)
}

func TestStack_EmptyOperations(t *testing.T) {
	s := structures.NewStack()

	assert.True(t, s.Empty())

	_, err := s.Pop()
	assert.Error(t, err)

	_, err = s.Top()
	assert.Error(t, err)
}

func TestStack_Serialization(t *testing.T) {
	filename := "test_stack.bin"
	defer os.Remove(filename)

	s := structures.NewStack()
	s.Push("1")
	s.Push("2")
	s.Push("3")

	require.NoError(t, s.SaveBinary(filename))

	s2 := structures.NewStack()
	require.NoError(t, s2.LoadBinary(filename))

	assert.Equal(t, 3, s2.Size())

	val, _ := s2.Top()
	assert.Equal(t, "3", val)
}

func TestStack_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	s := structures.NewStack()
	require.NoError(t, s.SaveBinary(filename))

	s2 := structures.NewStack()
	require.NoError(t, s2.LoadBinary(filename))
	assert.True(t, s2.Empty())
}

func TestStack_TextSerialization(t *testing.T) {
	filename := "test_stack.txt"
	defer os.Remove(filename)

	s := structures.NewStack()
	s.Push("X")
	s.Push("Y")

	require.NoError(t, s.SaveText(filename))

	s2 := structures.NewStack()
	require.NoError(t, s2.LoadText(filename))

	assert.Equal(t, 2, s2.Size())
}

func TestStack_LoadNonExistent(t *testing.T) {
	s := structures.NewStack()
	err := s.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = s.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

// Хэш-таблица
func TestHashTable_InsertGet(t *testing.T) {
	h := structures.NewHashTable(10)

	h.Insert("key1", 100)

	val, ok := h.Get("key1")
	assert.True(t, ok)
	assert.Equal(t, 100, val)

	_, ok = h.Get("key2")
	assert.False(t, ok)
}

func TestHashTable_Overwrite(t *testing.T) {
	h := structures.NewHashTable(10)
	h.Insert("k", 1)
	h.Insert("k", 2)

	assert.Equal(t, 1, h.Size())
	val, ok := h.Get("k")
	assert.True(t, ok)
	assert.Equal(t, 2, val)
}

func TestHashTable_Remove(t *testing.T) {
	h := structures.NewHashTable(10)
	h.Insert("k", 42)

	assert.True(t, h.Remove("k"))
	assert.False(t, h.Contains("k"))
	assert.Equal(t, 0, h.Size())

	assert.False(t, h.Remove("k"))
}

func TestHashTable_Contains(t *testing.T) {
	h := structures.NewHashTable(10)
	h.Insert("a", 1)
	h.Insert("b", 2)

	assert.True(t, h.Contains("a"))
	assert.True(t, h.Contains("b"))
	assert.False(t, h.Contains("c"))
}

func TestHashTable_Collisions(t *testing.T) {
	h := structures.NewHashTable(1)
	h.Insert("a", 1)
	h.Insert("b", 2)
	h.Insert("c", 3)

	assert.Equal(t, 3, h.Size())

	val, ok := h.Get("b")
	assert.True(t, ok)
	assert.Equal(t, 2, val)

	assert.True(t, h.Remove("b"))
	assert.Equal(t, 2, h.Size())
}

func TestHashTable_Clear(t *testing.T) {
	h := structures.NewHashTable(10)
	h.Insert("a", 1)
	h.Insert("b", 2)
	h.Clear()

	assert.Equal(t, 0, h.Size())
	assert.False(t, h.Contains("a"))
}

func TestHashTable_LargeDataset(t *testing.T) {
	h := structures.NewHashTable(10)

	for i := 0; i < 100; i++ {
		h.Insert(fmt.Sprintf("key%d", i), i)
	}

	assert.Equal(t, 100, h.Size())

	for i := 0; i < 100; i++ {
		val, ok := h.Get(fmt.Sprintf("key%d", i))
		assert.True(t, ok)
		assert.Equal(t, i, val)
	}

	for i := 0; i < 50; i++ {
		assert.True(t, h.Remove(fmt.Sprintf("key%d", i)))
	}

	assert.Equal(t, 50, h.Size())
}

func TestHashTable_EmptyOperations(t *testing.T) {
	h := structures.NewHashTable(10)

	assert.Equal(t, 0, h.Size())

	_, ok := h.Get("key")
	assert.False(t, ok)

	assert.False(t, h.Contains("key"))
	assert.False(t, h.Remove("key"))
}

func TestHashTable_Serialization(t *testing.T) {
	filename := "test_hash.bin"
	defer os.Remove(filename)

	h := structures.NewHashTable(10)
	h.Insert("k1", 100)
	h.Insert("k2", 200)

	require.NoError(t, h.SaveBinary(filename))

	h2 := structures.NewHashTable(10)
	require.NoError(t, h2.LoadBinary(filename))

	assert.Equal(t, 2, h2.Size())
	val, ok := h2.Get("k1")
	assert.True(t, ok)
	assert.Equal(t, 100, val)

	val, ok = h2.Get("k2")
	assert.True(t, ok)
	assert.Equal(t, 200, val)
}

func TestHashTable_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	h := structures.NewHashTable(10)
	require.NoError(t, h.SaveBinary(filename))

	h2 := structures.NewHashTable(10)
	require.NoError(t, h2.LoadBinary(filename))
	assert.Equal(t, 0, h2.Size())
}

func TestHashTable_TextSerialization(t *testing.T) {
	filename := "test_hash.txt"
	defer os.Remove(filename)

	h := structures.NewHashTable(10)
	h.Insert("k1", 100)
	h.Insert("k2", 200)

	require.NoError(t, h.SaveText(filename))

	h2 := structures.NewHashTable(10)
	require.NoError(t, h2.LoadText(filename))

	assert.Equal(t, 2, h2.Size())
	val, ok := h2.Get("k1")
	assert.True(t, ok)
	assert.Equal(t, 100, val)
}

func TestHashTable_LoadNonExistent(t *testing.T) {
	h := structures.NewHashTable(10)
	err := h.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = h.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}

// АВЛ-дерево
func TestAVLTree_InsertRemove(t *testing.T) {
	tree := structures.NewAVLTree()

	tree.Insert(10)
	tree.Insert(20)
	tree.Insert(5)

	assert.True(t, tree.Contains(10))
	assert.True(t, tree.Contains(20))
	assert.False(t, tree.Contains(15))
	assert.Equal(t, 3, tree.Size())

	tree.Remove(10)
	assert.False(t, tree.Contains(10))
	assert.Equal(t, 2, tree.Size())

	tree.Remove(99)
	assert.Equal(t, 2, tree.Size())
}

func TestAVLTree_InsertDuplicate(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(10)
	tree.Insert(10)
	tree.Insert(10)

	assert.Equal(t, 1, tree.Size())
}

func TestAVLTree_Inorder(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(20)
	tree.Insert(10)
	tree.Insert(30)
	tree.Insert(5)
	tree.Insert(15)

	inorder := tree.Inorder()
	assert.Equal(t, []int{5, 10, 15, 20, 30}, inorder)
}

func TestAVLTree_Min(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(50)
	tree.Insert(30)
	tree.Insert(70)

	val, err := tree.Min()
	require.NoError(t, err)
	assert.Equal(t, 30, val)

	emptyTree := structures.NewAVLTree()
	_, err = emptyTree.Min()
	assert.Error(t, err)
}

func TestAVLTree_RotateRight(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(30)
	tree.Insert(20)
	tree.Insert(10)

	assert.Equal(t, 3, tree.Size())
	assert.Equal(t, []int{10, 20, 30}, tree.Inorder())
}

func TestAVLTree_AllRotations(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(30)
	tree.Insert(10)
	tree.Insert(20)
	assert.Equal(t, []int{10, 20, 30}, tree.Inorder())

	tree2 := structures.NewAVLTree()
	tree2.Insert(10)
	tree2.Insert(20)
	tree2.Insert(30)
	assert.Equal(t, []int{10, 20, 30}, tree2.Inorder())

	tree3 := structures.NewAVLTree()
	tree3.Insert(10)
	tree3.Insert(30)
	tree3.Insert(20)
	assert.Equal(t, []int{10, 20, 30}, tree3.Inorder())
}

func TestAVLTree_RemoveAllCases(t *testing.T) {
	tree := structures.NewAVLTree()

	tree.Insert(50)
	tree.Insert(30)
	tree.Insert(70)
	tree.Insert(20)
	tree.Insert(40)
	tree.Insert(60)
	tree.Insert(80)

	assert.Equal(t, 7, tree.Size())

	tree.Remove(20)
	assert.False(t, tree.Contains(20))
	assert.Equal(t, 6, tree.Size())

	tree.Remove(30)
	assert.False(t, tree.Contains(30))
	assert.Equal(t, 5, tree.Size())

	tree.Remove(50)
	assert.False(t, tree.Contains(50))
	assert.Equal(t, 4, tree.Size())

	assert.True(t, tree.Contains(40))
	assert.True(t, tree.Contains(60))
	assert.True(t, tree.Contains(70))
	assert.True(t, tree.Contains(80))
}

func TestAVLTree_Clear(t *testing.T) {
	tree := structures.NewAVLTree()
	tree.Insert(1)
	tree.Insert(2)
	tree.Clear()

	assert.True(t, tree.Empty())
	assert.Equal(t, 0, tree.Size())
}

func TestAVLTree_Balanced(t *testing.T) {
	tree := structures.NewAVLTree()
	for i := 1; i <= 100; i++ {
		tree.Insert(i)
	}
	assert.Equal(t, 100, tree.Size())
	for i := 1; i <= 100; i++ {
		assert.True(t, tree.Contains(i))
	}
}

func TestAVLTree_EmptyOperations(t *testing.T) {
	tree := structures.NewAVLTree()

	assert.True(t, tree.Empty())
	assert.Equal(t, 0, tree.Size())

	_, err := tree.Min()
	assert.Error(t, err)

	assert.False(t, tree.Contains(10))

	tree.Remove(10)
}

func TestAVLTree_Serialization(t *testing.T) {
	filename := "test_avl.bin"
	defer os.Remove(filename)

	tree := structures.NewAVLTree()
	tree.Insert(10)
	tree.Insert(5)
	tree.Insert(15)
	tree.Insert(3)
	tree.Insert(7)

	require.NoError(t, tree.SaveBinary(filename))

	tree2 := structures.NewAVLTree()
	require.NoError(t, tree2.LoadBinary(filename))

	assert.Equal(t, 5, tree2.Size())
	assert.True(t, tree2.Contains(10))
	assert.True(t, tree2.Contains(5))
	assert.True(t, tree2.Contains(15))
	assert.True(t, tree2.Contains(3))
	assert.True(t, tree2.Contains(7))

	assert.Equal(t, []int{3, 5, 7, 10, 15}, tree2.Inorder())
}

func TestAVLTree_SerializeEmpty(t *testing.T) {
	filename := "test_empty.bin"
	defer os.Remove(filename)

	tree := structures.NewAVLTree()
	require.NoError(t, tree.SaveBinary(filename))

	tree2 := structures.NewAVLTree()
	require.NoError(t, tree2.LoadBinary(filename))
	assert.True(t, tree2.Empty())
}

func TestAVLTree_TextSerialization(t *testing.T) {
	filename := "test_avl.txt"
	defer os.Remove(filename)

	tree := structures.NewAVLTree()
	tree.Insert(10)
	tree.Insert(5)
	tree.Insert(15)

	require.NoError(t, tree.SaveText(filename))

	tree2 := structures.NewAVLTree()
	require.NoError(t, tree2.LoadText(filename))

	assert.Equal(t, 3, tree2.Size())
	assert.True(t, tree2.Contains(10))
	assert.True(t, tree2.Contains(5))
	assert.True(t, tree2.Contains(15))
}

func TestAVLTree_LoadNonExistent(t *testing.T) {
	tree := structures.NewAVLTree()
	err := tree.LoadBinary("nonexistent_file.bin")
	assert.Error(t, err)

	err = tree.LoadText("nonexistent_file.txt")
	assert.Error(t, err)
}
