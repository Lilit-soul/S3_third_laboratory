package tests

import (
	"lr3_go/structures"
	"testing"
)

func BenchmarkAVLTreeInsert(b *testing.B) {
	tree := structures.NewAVLTree()
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		tree.Insert(i)
	}
}

func BenchmarkHashTableInsert(b *testing.B) {
	h := structures.NewHashTable(1000)
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		h.Insert("key", i)
	}
}
