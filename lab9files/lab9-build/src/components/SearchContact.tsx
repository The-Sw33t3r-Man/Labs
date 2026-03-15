import SearchForm from "./SearchForm";
import ContactGrid from "./ContactGrid";
import type { ContactObject } from "../types/Contact";
import { useEffect, useState } from "react";

export default function SearchContact() {
  // const contacts: ContactObject[] = [
  //   {
  //     contactID: 1,
  //     name: "Jamie Mitchell",
  //     email: "jamiemitchell@trentu.ca",
  //     phoneType: "Work",
  //     phone: "(705) 748-1011, 7559",
  //     contactType: "Friend",
  //     dateAdded: "2003-09-18",
  //   },
  //   {
  //     contactID: 2,
  //     name: "Test User",
  //     email: "testuser@trentu.ca",
  //     phoneType: "Work",
  //     phone: "(705) 748-1011, 7002",
  //     contactType: "Family, Friend",
  //     dateAdded: "2023-09-18",
  //   },
  // ];
  function getContacts(name: string): void {
    console.log(name);
    setSname(name);
  }
  const [contacts, setContacts] = useState<ContactObject[] | null>(null);
  const [sname, setSname] = useState<string>("");
  useEffect(() => {
    // Base API URL (no search yet)
    const baseUrl =
  "https://loki.trentu.ca/~sylvesterezeh/3430/labs/lab9/api/contacts";
    
    // If sname is empty, get *all* contacts. Otherwise, search.
    const url =
      sname.trim().length > 0
        ? `${baseUrl}?search=${encodeURIComponent(sname)}`
        : baseUrl;
    fetch(url)
      .then((res) => {
        if (!res.ok) {
          throw new Error("Network response was not ok");
        }
        return res.json();
      })
      .then((data: ContactObject[]) => {
        setContacts(data);
        console.log(data);
      })
      .catch((err) => {
        console.error("Erroe fetching contacts:", err);
        setContacts(null);
      });
  }, [sname]);

  return (
    <>
      <SearchForm search={getContacts} />

      {contacts && <ContactGrid Contacts={contacts} />}
    </>
  );
}
