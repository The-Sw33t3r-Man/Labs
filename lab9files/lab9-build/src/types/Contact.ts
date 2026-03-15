interface ContactObject {
  contactID: number;

  userID: number;
  name: string;
  email: string
  phoneType: "Mobile" | "Home" | "Work" | "";
  phone: string;
  contactType: string; //really should be a union, but not stored ideally in database
  dateAdded: string; // should be date, but json encoding turns it into a string
}
export type { ContactObject };
