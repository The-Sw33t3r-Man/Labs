import type { Person } from "../types/types";

export default function PersonCard({ person }: { person: Person }) {
  return (
    <article>
      <h2>{person.name}</h2>
    </article>
  );
}


