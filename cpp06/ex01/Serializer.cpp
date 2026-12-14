#include "Serializer.hpp"

Serializer::Serializer() {
}

Serializer::Serializer(const Serializer &other) {
	(void)other;
}

Serializer &Serializer::operator=(const Serializer &other) {
	(void)other;
	return *this;
}

Serializer::~Serializer() {
}

// pointer -> number
// reinterpret_cast just looks at the same bits as another type
uintptr_t Serializer::serialize(Data *ptr) {
	return reinterpret_cast<uintptr_t>(ptr);
}

// number -> pointer
Data *Serializer::deserialize(uintptr_t raw) {
	return reinterpret_cast<Data *>(raw);
}
