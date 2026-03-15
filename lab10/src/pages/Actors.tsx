import { useEffect, useState } from "react";
import NavBar from "../components/NavBar";
import PersonCard from "../components/PersonCard";
import type { Person } from "../types/types";

export default function Actors() {
  const [actors, setActors] = useState<Person[]>([]);

  useEffect(() => {
    fetch("actors.json")
      .then(res => res.json())
      .then(data => setActors(data));
  }, []);

  return (
    <>
      <header>
        <NavBar />
      </header>

      <h1>Actors Page</h1>

      {actors.map(actor => (
        <PersonCard key={actor.id} person={actor} />
      ))}
    </>
  );
}
