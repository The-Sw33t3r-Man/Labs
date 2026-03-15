// ====================================
// Define Advanced Types Here
// ====================================

type Grade = [string, number];

enum StudentYear {
    First = 1,
    Second,
    Third,
    Fourth
}

type FeeType = "Domestic" | "International";

interface Student {
    name: string;
    readonly id: number;
    currentYear: StudentYear;
    tuition: FeeType;
    grades: Grade[];
    scholarship?: string;
}

// ====================================
// Part E Function
// ====================================

function searchStudent(term: number | string, students: Student[]): Student | undefined {
    if (typeof term === "number") {
        return students.find((student: Student): boolean => student.id === term);
    } else {
        return students.find((student: Student): boolean => student.name === term);
    }
}

// ====================================
// Results div already selected in starter
// ====================================

const resultsDiv: HTMLDivElement = document.querySelector("#results") as HTMLDivElement;

// ====================================
// Part B – Typed Variables
// ====================================

document.querySelector("#partB")!.addEventListener("click", (): void => {
    const name: string = "Sylvester";
    const id: number = 771803;

    resultsDiv.innerText = `${name} has student number ${id}.`;
});

// ====================================
// Part C – Enums, Tuples & Union Literals
// ====================================

document.querySelector("#partC")!.addEventListener("click", (): void => {
    const name: string = "Sylvester";
    const id: number = 771803;

    const currentYear: StudentYear = StudentYear.Fourth;
    const tuition: FeeType = "International";

    const grades: Grade[] = [
        ["cois1010", 92],
        ["cois3430", 88]
    ];

    resultsDiv.innerText = `${name} has student number ${id}. They are in year ${currentYear} of their studies, pay ${tuition} tuition, and got ${grades[1][1]} in ${grades[1][0]}.`;
});

// ====================================
// Part D – Interfaces
// ====================================

document.querySelector("#partD")!.addEventListener("click", (): void => {
    const student1: Student = {
        name: "Sylvester",
        id: 771803,
        currentYear: StudentYear.Fourth,
        tuition: "International",
        grades: [
            ["cois1010", 92],
            ["cois3430", 88]
        ],
        scholarship: "Trent Entrance Scholarship"
    };

    const student2: Student = {
        name: "Jamie",
        id: 12345,
        currentYear: StudentYear.Second,
        tuition: "Domestic",
        grades: [
            ["cois1010", 75],
            ["cois2430", 81]
        ]
    };

    console.log(student1);
    console.log(student2);

    resultsDiv.innerText = "Check the console for the two Student objects.";
});

// ====================================
// Part E – Functions & Narrowing
// ====================================

document.querySelector("#partE")!.addEventListener("click", (): void => {
    const student1: Student = {
        name: "Sylvester",
        id: 771803,
        currentYear: StudentYear.Fourth,
        tuition: "International",
        grades: [
            ["cois1010", 92],
            ["cois3430", 88]
        ],
        scholarship: "Trent Entrance Scholarship"
    };

    const student2: Student = {
        name: "Jamie",
        id: 12345,
        currentYear: StudentYear.Second,
        tuition: "Domestic",
        grades: [
            ["cois1010", 75],
            ["cois2430", 81]
        ]
    };

    const students: Student[] = [student1, student2];

    const foundById: Student | undefined = searchStudent(771803, students);

    if (foundById !== undefined) {
        resultsDiv.innerText = `${foundById.name} has student number ${foundById.id}.`;
    } else {
        resultsDiv.innerText = "This student couldn't be found";
    }

    console.log(searchStudent("Jamie", students));
    console.log(searchStudent("Nobody", students));
});

