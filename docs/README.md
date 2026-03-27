# Smart Ptrs

В этом репозитории собраны учебные реализации нескольких видов умных указателей на C++.

## Что есть в проекте

- `UniquePtr` - указатель с исключительным владением объектом.
- `SharedPtr` - указатель с разделяемым владением через контрольный блок.
- `WeakPtr` - невладеющая ссылка на объект, управляемый `SharedPtr`.
- `EnableSharedFromThis` - механизм, позволяющий объекту безопасно получить `SharedPtr` на самого себя.
- `IntrusivePtr` - указатель со счётчиком ссылок, встроенным прямо в объект.

## Структура репозитория

- `unique/` - реализация `UniquePtr` и вспомогательных компонентов.
- `shared/` - реализация `SharedPtr`.
- `weak/` - реализация `WeakPtr`.
- `shared-from-this/` - реализация `EnableSharedFromThis`.
- `intrusive/` - реализация `IntrusivePtr`.
- `docs/` - документация к проекту. 

## Сборка

```bash
mkdir build
cd build
cmake ..
make
```

## Как подключать библиотеку

Достаточно прописать в cmake:
```cmake
add_executable(example main.cpp)
target_link_libraries(example PRIVATE smart_ptrs)
```

## Дополнительные материалы

Подробное описание устройства задания и ожидаемой функциональности находится в [task.md](task.md).
Отдельные замечания по интрузивным указателям собраны в [intrusive.md](intrusive.md).
