import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import mapper

Window {
    id: root
    width: 1200
    height: 800
    visible: true
    title: "Каталог книг — паттерн Mapper"
    color: "#f5f5f5"

    BookModel { id: bookModel }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16

        // Left panel: book list + search
        ColumnLayout {
            Layout.preferredWidth: 400
            Layout.fillHeight: true
            spacing: 8

            TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Поиск по названию..."
                onTextChanged: bookModel.filterBooks(text)
            }

            ListView {
                id: bookList
                Layout.fillWidth: true
                Layout.fillHeight: true
                model: bookModel
                clip: true
                currentIndex: bookModel.currentIndex

                delegate: ItemDelegate {
                    width: bookList.width
                    highlighted: bookList.currentIndex === index
                    onClicked: bookModel.currentIndex = index

                    contentItem: ColumnLayout {
                        spacing: 2
                        Label {
                            text: model.title
                            font.bold: true
                            font.pixelSize: 15
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                        Label {
                            text: model.authors
                            font.pixelSize: 12
                            color: "#666"
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }
                    }
                }

                ScrollBar.vertical: ScrollBar {}
            }

            RowLayout {
                spacing: 8
                Button {
                    text: "Добавить"
                    onClicked: {
                        dialog.editMode = false
                        dialog.open()
                    }
                }
                Button {
                    text: "Редактировать"
                    enabled: bookModel.currentIndex >= 0
                    onClicked: {
                        dialog.editMode = true
                        dialog.open()
                    }
                }
                Button {
                    text: "Удалить"
                    enabled: bookModel.currentIndex >= 0
                    onClicked: bookModel.removeBook(bookModel.currentBookId())
                }
            }
        }

        // Right panel: book details
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            radius: 8
            border.color: "#ddd"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 16

                Label {
                    text: bookModel.currentIndex >= 0 ? "Карточка книги" : "Выберите книгу"
                    font.pixelSize: 22
                    font.bold: true
                    color: "#333"
                }

                GridLayout {
                    columns: 2
                    columnSpacing: 16
                    rowSpacing: 12
                    visible: bookModel.currentIndex >= 0

                    Label { text: "Название:"; font.bold: true; color: "#555" }
                    Label { text: bookModel.currentTitle; font.pixelSize: 16 }

                    Label { text: "Год:"; font.bold: true; color: "#555" }
                    Label { text: bookModel.currentYear > 0 ? bookModel.currentYear : ""; font.pixelSize: 16 }

                    Label { text: "Жанр:"; font.bold: true; color: "#555" }
                    Label { text: bookModel.currentGenre; font.pixelSize: 16 }

                    Label { text: "Авторы:"; font.bold: true; color: "#555" }
                    Label { text: bookModel.currentAuthors; font.pixelSize: 16; wrapMode: Text.Wrap; Layout.fillWidth: true }
                }

                Item { Layout.fillHeight: true }
            }
        }
    }

    // Add/Edit dialog
    Dialog {
        id: dialog
        property bool editMode: false

        title: editMode ? "Редактировать книгу" : "Добавить книгу"
        modal: true
        anchors.centerIn: parent
        width: 500
        standardButtons: Dialog.Ok | Dialog.Cancel

        onAboutToShow: {
            let genres = bookModel.allGenres()
            genreModel.clear()
            for (let g of genres)
                genreModel.append(g)

            let authors = bookModel.allAuthors()
            authorRepeaterModel.clear()
            for (let a of authors)
                authorRepeaterModel.append({id: a.id, name: a.name, checked: false})

            if (editMode) {
                titleField.text = bookModel.currentTitle
                yearField.text = bookModel.currentYear
                // Select genre
                let gid = bookModel.currentGenreId()
                for (let i = 0; i < genreModel.count; i++) {
                    if (genreModel.get(i).id === gid) {
                        genreCombo.currentIndex = i
                        break
                    }
                }
                // Check authors
                let aids = bookModel.currentAuthorIds()
                for (let i = 0; i < authorRepeaterModel.count; i++) {
                    let authorId = authorRepeaterModel.get(i).id
                    authorRepeaterModel.setProperty(i, "checked", aids.indexOf(authorId) >= 0)
                }
            } else {
                titleField.text = ""
                yearField.text = ""
                genreCombo.currentIndex = 0
            }
        }

        onAccepted: {
            let selectedAuthors = []
            for (let i = 0; i < authorRepeaterModel.count; i++) {
                if (authorRepeaterModel.get(i).checked)
                    selectedAuthors.push(authorRepeaterModel.get(i).id)
            }

            let genreId = genreModel.count > 0 ? genreModel.get(genreCombo.currentIndex).id : 0
            let year = parseInt(yearField.text) || 0

            if (editMode)
                bookModel.updateBook(bookModel.currentBookId(), titleField.text, year, genreId, selectedAuthors)
            else
                bookModel.addBook(titleField.text, year, genreId, selectedAuthors)
        }

        contentItem: ColumnLayout {
            spacing: 12

            Label { text: "Название" }
            TextField {
                id: titleField
                Layout.fillWidth: true
            }

            Label { text: "Год" }
            TextField {
                id: yearField
                Layout.fillWidth: true
                validator: IntValidator { bottom: 0; top: 9999 }
            }

            Label { text: "Жанр" }
            ComboBox {
                id: genreCombo
                Layout.fillWidth: true
                model: ListModel { id: genreModel }
                textRole: "name"
            }

            Label { text: "Авторы" }
            ColumnLayout {
                spacing: 4
                Repeater {
                    model: ListModel { id: authorRepeaterModel }
                    delegate: CheckBox {
                        text: model.name
                        checked: model.checked
                        onCheckedChanged: {
                            if (model.index >= 0)
                                authorRepeaterModel.setProperty(model.index, "checked", checked)
                        }
                    }
                }
            }
        }
    }
}
