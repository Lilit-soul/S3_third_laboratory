package structures

type Serializable interface {
	// Бинарный файл
	SaveBinary(path string) error
	LoadBinary(path string) error
	// JSON
	SaveText(path string) error
	LoadText(path string) error
}
