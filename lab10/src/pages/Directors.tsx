import { useEffect, useState } from "react";
import NavBar from "../components/NavBar";
import PersonCard from "../components/PersonCard";
import type { Person } from "../types/types";

export default function Directors() {
  const [directors, setDirectors] = useState<Person[]>([]);

  useEffect(() => {
    fetch("directors.json")
      .then(res => res.json())
      .then(data => setDirectors(data));
  }, []);

  return (
    <>
      <header>
        <NavBar />
      </header>

      <h1>Directors Page</h1>

      {directors.map(director => (
        <PersonCard key={director.id} person={director} />
      ))}
    </>
  );
}
