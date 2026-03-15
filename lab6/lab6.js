// ====================================
// Define Advanced Types Here
// ====================================
var Year;
(function (Year) {
    Year[Year["First"] = 1] = "First";
    Year[Year["Second"] = 2] = "Second";
    Year[Year["Third"] = 3] = "Third";
    Year[Year["Fourth"] = 4] = "Fourth";
})(Year || (Year = {}));
// ====================================
// Part E Function
// ====================================
function search(term, students) {
    if (typeof term === "number") {
        return students.find(function (student) { return student.id === term; });
    }
    else {
        return students.find(function (student) { return student.name === term; });
    }
}
// ====================================
// Results div already selected in starter
// ====================================
var results = document.querySelector("#results");
// ====================================
// Part B – Typed Variables
// ====================================
document.querySelector("#partB").addEventListener("click", function () {
    var name = "Sylvester";
    var id = 771803;
    results.innerText = "".concat(name, " has student number ").concat(id, ".");
});
// ====================================
// Part C – Enums, Tuples & Union Literals
// ====================================
document.querySelector("#partC").addEventListener("click", function () {
    var name = "Sylvester";
    var id = 771803;
    var currentYear = Year.Fourth;
    var tuition = "International";
    var grades = [
        ["cois1010", 92],
        ["cois3430", 88]
    ];
    results.innerText = "".concat(name, " has student number ").concat(id, ". They are in year ").concat(currentYear, " of their studies, pay ").concat(tuition, " tuition, and got ").concat(grades[1][1], " in ").concat(grades[1][0], ".");
});
// ====================================
// Part D – Interfaces
// ====================================
document.querySelector("#partD").addEventListener("click", function () {
    var student1 = {
        name: "Sylvester",
        id: 771803,
        currentYear: Year.Fourth,
        tuition: "International",
        grades: [
            ["cois1010", 92],
            ["cois3430", 88]
        ],
        scholarship: "Trent Entrance Scholarship"
    };
    var student2 = {
        name: "Jamie",
        id: 12345,
        currentYear: Year.Second,
        tuition: "Domestic",
        grades: [
            ["cois1010", 75],
            ["cois2430", 81]
        ]
    };
    console.log(student1);
    console.log(student2);
    results.innerText = "Check the console for the two Student objects.";
});
// ====================================
// Part E – Functions & Narrowing
// ====================================
document.querySelector("#partE").addEventListener("click", function () {
    var student1 = {
        name: "Sylvester",
        id: 771803,
        currentYear: Year.Fourth,
        tuition: "International",
        grades: [
            ["cois1010", 92],
            ["cois3430", 88]
        ],
        scholarship: "Trent Entrance Scholarship"
    };
    var student2 = {
        name: "Jamie",
        id: 12345,
        currentYear: Year.Second,
        tuition: "Domestic",
        grades: [
            ["cois1010", 75],
            ["cois2430", 81]
        ]
    };
    var students = [student1, student2];
    var foundById = search(771803, students);
    if (foundById !== undefined) {
        results.innerText = "".concat(foundById.name, " has student number ").concat(foundById.id, ".");
    }
    else {
        results.innerText = "This student couldn't be found";
    }
    console.log(search("Jamie", students));
    console.log(search("Nobody", students));
});
